#include "operations.h"
#include "i18n.h"
#include <cfgmgr32.h>
#include <shellapi.h>
#include <algorithm>
#include <cstring>
#include <sstream>

// ── Helpers ──────────────────────────────────────────────

// Quote a string as a single-quoted shell argument ('\'' escaping)
static std::wstring q(const std::wstring& s) {
    std::wstring r = L"'";
    for (wchar_t c : s) {
        if (c == L'\'') r += L"'\\''";
        else r += c;
    }
    r += L"'";
    return r;
}

static std::wstring trimmed(std::wstring s) {
    const wchar_t* ws = L" \t\r\n";
    s.erase(s.find_last_not_of(ws) + 1);
    s.erase(0, s.find_first_not_of(ws));
    return s;
}

static std::vector<std::wstring> split(const std::wstring& s, wchar_t sep) {
    std::vector<std::wstring> parts;
    std::wistringstream ss(s);
    std::wstring part;
    while (std::getline(ss, part, sep)) parts.push_back(part);
    return parts;
}

static std::wstring lastLine(const std::wstring& out) {
    const std::wstring s = trimmed(out);
    return trimmed(s.substr(s.rfind(L'\n') + 1));
}

// What a failed command had to say, short enough for a message box
static std::wstring failureText(const CommandResult& r) {
    if (r.timedOut) return tr(S_OP_TIMED_OUT);
    std::wstring s = trimmed(r.output.empty() ? r.error : r.output);
    if (s.empty()) return trf(S_OP_EXIT_CODE, r.exitCode);
    return s.size() > 600 ? L"..." + s.substr(s.size() - 600) : s;
}

static std::wstring physicalDrive(int diskNum) {
    return L"\\\\.\\PHYSICALDRIVE" + std::to_wstring(diskNum);
}

static bool sameSize(uint64_t a, uint64_t b) {
    return (a > b ? a - b : b - a) < 1024 * 1024;
}

std::wstring FormatSize(uint64_t bytes) {
    const wchar_t* units[] = {L"B", L"KB", L"MB", L"GB", L"TB"};
    double sz = (double)bytes;
    int i = 0;
    for (; sz >= 1024.0 && i < 4; i++) sz /= 1024.0;
    wchar_t buf[64];
    swprintf_s(buf, L"%.1f %s", sz, units[i]);
    return buf;
}

bool PartitionInfo::isService() const {
    return typeId == L"System" || typeId == L"Reserved" || typeId == L"Recovery" || fs == L"swap";
}

static std::wstring uncPath(const std::wstring& distro, const std::wstring& mountPoint) {
    std::wstring p = mountPoint;
    std::replace(p.begin(), p.end(), L'/', L'\\');
    return L"\\\\wsl.localhost\\" + distro + p;
}

// ── Parsing ──────────────────────────────────────────────

constexpr size_t kHeadBytes = 68 * 1024;  // the btrfs superblock is the farthest, at 64 KB

std::wstring fsFromBytes(const unsigned char* b, size_t n) {
    auto at = [&](size_t off, const char* magic, size_t len) {
        return off + len <= n && memcmp(b + off, magic, len) == 0;
    };
    if (at(0, "LUKS\xba\xbe", 6)) return L"luks";
    for (size_t sector = 0; sector < 4; sector++)
        if (at(sector * 512, "LABELONE", 8)) return L"lvm";
    if (at(0, "XFSB", 4)) return L"xfs";
    if (at(3, "NTFS    ", 8)) return L"ntfs";
    if (at(3, "EXFAT   ", 8)) return L"exfat";
    if (at(0x10040, "_BHRfS_M", 8)) return L"btrfs";
    if (at(4086, "SWAPSPACE2", 10)) return L"swap";
    if (at(1080, "\x53\xef", 2)) return L"ext4";
    if (at(82, "FAT32", 5) || at(54, "FAT1", 4)) return L"vfat";
    return L"";
}

std::wstring labelFromBytes(const std::wstring& fs, const unsigned char* b, size_t n) {
    size_t at = 0, len = 0;
    if (fs == L"ext4")  { at = 1024 + 120; len = 16; }
    if (fs == L"xfs")   { at = 108; len = 12; }
    if (fs == L"btrfs") { at = 0x10000 + 299; len = 256; }
    if (fs == L"luks" && n > 7 && b[7] == 2) { at = 24; len = 48; }  // the first version has none
    if (at + len > n) return L"";
    wchar_t text[256];
    const int size = MultiByteToWideChar(CP_UTF8, 0, (const char*)b + at, (int)strnlen((const char*)b + at, len), text, 256);
    return std::wstring(text, size);
}

std::wstring blkidValue(const std::wstring& out, const std::wstring& key) {
    const std::wstring start = L" " + key + L"=\"";  // the space keeps PTTYPE and PARTLABEL out
    size_t a = out.find(start);
    if (a == std::wstring::npos) return L"";
    a += start.size();
    return out.substr(a, out.find(L'"', a) - a);
}

std::wstring fsFromBlkid(const std::wstring& out) {
    const std::wstring t = blkidValue(out, L"TYPE");
    if (t == L"crypto_LUKS") return L"luks";
    if (t == L"LVM2_member") return L"lvm";
    return t;
}

std::wstring cleanMountPoint(const std::wstring& path) {
    if (path.empty() || path[0] != L'/' || path.find_first_of(L" \t\r\n\\\"'#") != std::wstring::npos) return L"";
    std::wstring clean;
    for (auto& part : split(path, L'/')) {
        if (part == L"..") return L"";
        if (!part.empty() && part != L".") clean += L"/" + part;
    }
    return clean;
}

std::wstring instanceIdFromPath(const std::wstring& path) {
    const size_t end = path.rfind(L"#{");
    if (path.rfind(L"\\\\?\\", 0) != 0 || end == std::wstring::npos) return L"";
    std::wstring id = path.substr(4, end - 4);
    std::replace(id.begin(), id.end(), L'#', L'\\');
    return id;
}

std::wstring vgFromMapperName(const std::wstring& name) {
    std::wstring vg;
    for (size_t i = 0; i < name.size(); i++) {
        if (name[i] == L'-') {
            if (i + 1 >= name.size() || name[i + 1] != L'-') return vg;
            i++;
        }
        vg += name[i];
    }
    return L"";  // no single dash: not a logical volume
}

std::wstring pickDevice(const std::map<std::wstring, uint64_t>& before,
                        const std::map<std::wstring, uint64_t>& after, uint64_t size, bool justAttached) {
    std::vector<std::wstring> fresh, sized;
    for (auto& [name, bytes] : after) {
        if (justAttached && before.count(name)) continue;
        fresh.push_back(name);
        if (sameSize(bytes, size)) sized.push_back(name);
    }
    if (justAttached && fresh.size() == 1) return fresh[0];
    // Two disks of one size cannot be told apart: better to refuse than to open the wrong one
    return sized.size() == 1 ? sized[0] : L"";
}

bool parseMountLine(const std::wstring& line, MountedVolume& v, std::wstring& base) {
    // mount point|fs|options|disk|first sector|layers, innermost first
    auto f = split(line, L'|');
    if (f.size() < 5 || f[0].empty() || f[3].empty()) return false;
    v.mountPoint = f[0];
    v.type = f[1];
    v.readOnly = f[2] == L"ro" || f[2].rfind(L"ro,", 0) == 0;
    base = f[3];
    try {
        v.partOffset = std::stoull(f[4]) * 512;
    } catch (...) { return false; }
    v.closeCmds.clear();
    if (f.size() > 5) {
        for (auto& layer : split(f[5], L' ')) {
            const size_t colon = layer.find(L':');
            if (colon == std::wstring::npos) continue;
            const std::wstring kind = layer.substr(0, colon), name = layer.substr(colon + 1);
            if (kind == L"CRYPT") {
                v.closeCmds.push_back(L"cryptsetup luksClose " + q(name));
                v.type = L"luks + " + v.type;
            } else if (kind == L"LVM" && !vgFromMapperName(name).empty()) {
                v.closeCmds.push_back(L"vgchange -an " + q(vgFromMapperName(name)));
                v.type = L"lvm + " + v.type;
            }
        }
    }
    return true;
}

// ── Disk discovery ───────────────────────────────────────

// Leaves both empty when the disk cannot be read, e.g. while it is attached to WSL
static void readHead(HANDLE disk, uint64_t offset, std::wstring& fs, std::wstring& label) {
    std::vector<unsigned char> buf(kHeadBytes);
    LARGE_INTEGER pos; pos.QuadPart = (LONGLONG)offset;
    DWORD got = 0;
    if (disk == INVALID_HANDLE_VALUE || !SetFilePointerEx(disk, pos, nullptr, FILE_BEGIN) ||
        !ReadFile(disk, buf.data(), (DWORD)buf.size(), &got, nullptr))
        return;
    fs = fsFromBytes(buf.data(), got);
    label = labelFromBytes(fs, buf.data(), got);
}

bool Operations::getPhysicalDisks(std::vector<DiskInfo>& disks) {
    auto r = bridge.runPowerShell(
        L"Get-Disk | ForEach-Object {"
        L"  $d=$_; $pp=Get-Partition -DiskNumber $d.Number -EA SilentlyContinue;"
        L"  $pi=''; if($pp){$pi=($pp|ForEach-Object{"
        L"    \"$($_.PartitionNumber)|$($_.Size)|$($_.Offset)|$($_.Type)|$($_.DriveLetter)\""
        L"  }) -join ';'};"
        L"  \"$($d.Number)\t$($d.FriendlyName)\t$($d.Size)\t$($d.BusType)\t"
        L"$($d.Path)\t$($d.IsSystem)\t$($d.IsBoot)\t$($d.IsOffline)\t$pi\""
        L"}");
    if (!r.success()) return false;

    for (auto& line : split(r.output, L'\n')) {
        auto cols = split(trimmed(line), L'\t');
        if (cols.size() < 8) continue;
        DiskInfo d;
        try {
            d.number = std::stoi(cols[0]);
            d.sizeBytes = std::stoull(cols[2]);
        } catch (...) { continue; }
        if (d.sizeBytes == 0) continue;  // a card reader without a card
        d.model = cols[1];
        d.busType = cols[3];
        d.instanceId = instanceIdFromPath(cols[4]);
        d.isSystem = cols[5] == L"True";
        d.isBoot = cols[6] == L"True";
        d.isOffline = cols[7] == L"True";
        if (cols.size() > 8) {
            for (auto& item : split(cols[8], L';')) {
                auto f = split(item, L'|');
                if (f.size() < 4) continue;
                PartitionInfo p;
                try {
                    p.number = std::stoi(f[0]);
                    p.sizeBytes = std::stoull(f[1]);
                    p.offset = std::stoull(f[2]);
                } catch (...) { continue; }
                p.typeId = f[3];
                if (f.size() > 4) p.letter = f[4];
                d.partitions.push_back(p);
            }
        }
        if (!d.isSystem && !d.isBoot) {
            HANDLE h = CreateFileW(physicalDrive(d.number).c_str(), GENERIC_READ,
                                   FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
            for (auto& p : d.partitions) readHead(h, p.offset, p.fs, p.label);
            if (d.partitions.empty()) readHead(h, 0, d.fs, d.label);
            if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
        }
        disks.push_back(std::move(d));
    }
    return true;
}

// ── Attach / release ─────────────────────────────────────

std::map<std::wstring, uint64_t> Operations::blockDevices(const std::wstring& distro) {
    std::map<std::wstring, uint64_t> devices;
    auto r = bridge.runWSL(L"for d in /sys/block/sd*; do echo \"${d##*/} $(cat $d/size)\"; done", distro);
    for (auto& line : split(r.output, L'\n')) {
        std::wistringstream ss(line);
        std::wstring name;
        uint64_t sectors;
        if (ss >> name >> sectors) devices[name] = sectors * 512;  // always 512, whatever the disk uses
    }
    return devices;
}

// Output for fsFromBlkid(). The blkid of busybox does not know LVM, hence the second
// look at the first sectors.
static std::wstring probe(const std::wstring& device) {
    return L"blkid " + device + L" 2>/dev/null; dd if=" + device +
           L" bs=512 count=4 2>/dev/null | grep -q LABELONE && echo ' TYPE=\"LVM2_member\"'; true";
}

// Finds the disks an earlier run left attached. WSL takes a disk offline in Windows for
// as long as it holds it, and Windows then knows little about what is on it: the
// partitions and their types come from the Linux side.
void Operations::findAttached(std::vector<DiskInfo>& disks, const std::wstring& distro) {
    auto candidate = [](const DiskInfo& d) { return d.isOffline && !d.isSystem && !d.isBoot; };
    if (std::none_of(disks.begin(), disks.end(), candidate)) return;
    const auto devices = blockDevices(distro);
    for (auto& d : disks) {
        if (!candidate(d)) continue;
        auto known = m_attached.find(d.number);
        if (known != m_attached.end()) {
            auto dev = devices.find(known->second.device);
            if (dev == devices.end() || !sameSize(dev->second, d.sizeBytes)) { m_attached.erase(known); known = m_attached.end(); }
        }
        if (known == m_attached.end()) {
            const auto twins = std::count_if(disks.begin(), disks.end(), [&](const DiskInfo& o) {
                return candidate(o) && sameSize(o.sizeBytes, d.sizeBytes);
            });
            const std::wstring name = twins == 1 ? pickDevice({}, devices, d.sizeBytes, false) : L"";
            if (name.empty()) continue;
            known = m_attached.emplace(d.number, Attached{name, d.instanceId}).first;
        }

        const std::wstring& base = known->second.device;
        auto r = bridge.runWSL(L"for p in /sys/block/" + base + L" /sys/block/" + base + L"/" + base + L"*; do n=${p##*/};"
                               L" echo \"$(cat $p/partition 2>/dev/null || echo 0) $(cat $p/start 2>/dev/null || echo 0)"
                               L" $(cat $p/size) $({ " + probe(L"/dev/$n") + L"; } | tr '\\n' ' ')\"; done", distro);
        const bool ask = d.partitions.empty();
        for (auto& line : split(r.output, L'\n')) {
            std::wistringstream ss(line);
            PartitionInfo p;
            std::wstring rest;
            if (!(ss >> p.number >> p.offset >> p.sizeBytes)) continue;
            std::getline(ss, rest);
            p.offset *= 512;
            p.sizeBytes *= 512;
            p.fs = fsFromBlkid(rest);
            p.label = blkidValue(rest, L"LABEL");
            if (p.number == 0) { d.fs = p.fs; d.label = p.label; continue; }
            if (ask) d.partitions.push_back(p);
            for (auto& w : d.partitions) if (w.offset == p.offset && w.fs.empty()) { w.fs = p.fs; w.label = p.label; }
        }
        std::sort(d.partitions.begin(), d.partitions.end(), [](const PartitionInfo& a, const PartitionInfo& b) { return a.offset < b.offset; });
    }
}

// The disk is always attached bare. Letting wsl.exe mount a partition would mount it
// read-write, and a read-only mount of the same device is then refused by the kernel.
std::wstring Operations::attachDisk(const DiskInfo& disk, const std::wstring& distro, std::wstring& msg) {
    const auto before = blockDevices(distro);
    auto known = m_attached.find(disk.number);
    if (known != m_attached.end()) {
        auto dev = before.find(known->second.device);
        if (dev != before.end() && sameSize(dev->second, disk.sizeBytes)) return known->second.device;
        m_attached.erase(known);
    }

    auto r = bridge.runWslExe(L"--mount " + physicalDrive(disk.number) + L" --bare");
    const std::wstring out = r.output;
    const bool already = !r.success() && (out.find(L"ALREADY_ATTACHED") != std::wstring::npos ||
                                          out.find(L"already") != std::wstring::npos ||
                                          out.find(L"уже") != std::wstring::npos);  // localized wsl.exe
    if (!r.success() && !already) {
        const bool denied = out.find(L"ACCESSDENIED") != std::wstring::npos || out.find(L"denied") != std::wstring::npos ||
                            out.find(L"тказано") != std::wstring::npos;
        msg = denied ? tr(S_OP_ACCESS_DENIED) : failureText(r);
        return L"";
    }

    for (int i = 0; i < 15; i++) {  // the device shows up a moment later
        if (i) Sleep(200);
        const std::wstring name = pickDevice(before, blockDevices(distro), disk.sizeBytes, !already);
        if (!name.empty()) {
            m_attached[disk.number] = {name, disk.instanceId};
            return name;
        }
        if (already) break;
    }
    msg = tr(S_DEVICE_NOT_FOUND);
    if (!already) bridge.runWslExe(L"--unmount " + physicalDrive(disk.number));
    return L"";
}

// Gives the disk back to Windows unless another volume on it is still in use
bool Operations::releaseDisk(int diskNum, std::wstring& msg) {
    if (diskNum < 0) return true;
    for (auto& v : mounted()) if (v.diskNumber == diskNum) return true;
    auto r = bridge.runWslExe(L"--unmount " + physicalDrive(diskNum));
    if (!r.success()) { msg = trf(S_OP_DETACH_FAILED, failureText(r).c_str()); return false; }
    m_attached.erase(diskNum);
    return true;
}

// Windows and Linux number partitions differently, the offset is the same for both
std::wstring Operations::partitionDevice(const std::wstring& base, uint64_t offset, const std::wstring& distro) {
    const std::wstring script =
        L"for p in /sys/block/" + base + L"/" + base + L"*; do"
        L" [ \"$(cat $p/start 2>/dev/null)\" = " + std::to_wstring(offset / 512) + L" ] && echo ${p##*/}; done; true";
    for (int i = 0; i < 15; i++) {
        if (i) Sleep(200);
        const std::wstring name = lastLine(bridge.runWSL(script, distro).output);
        if (name.rfind(base, 0) == 0) return L"/dev/" + name;
    }
    return L"";
}

// ── Connect ──────────────────────────────────────────────

std::wstring Operations::detectType(const std::wstring& device, const std::wstring& distro) {
    return fsFromBlkid(bridge.runWSL(probe(q(device)), distro).output);
}

bool Operations::ensureTool(const std::wstring& cmd, const std::wstring& package,
                            const std::wstring& distro, std::wstring& msg) {
    const std::wstring have = L"command -v " + cmd + L" >/dev/null";
    if (bridge.runWSL(have, distro).success()) return true;
    if (!confirm(trf(S_INSTALL_TOOLS, package.c_str(), distro.c_str()), false)) { msg.clear(); return false; }
    auto r = bridge.runWSL(
        L"has() { command -v $1 >/dev/null; }\n"
        L"if has apt-get; then export DEBIAN_FRONTEND=noninteractive; apt-get update && apt-get install -y " + package + L"\n"
        L"elif has apk; then apk add " + package + L"\n"
        L"elif has dnf; then dnf install -y " + package + L"\n"
        L"elif has zypper; then zypper -n install " + package + L"\n"
        L"elif has pacman; then pacman -S --noconfirm --needed " + package + L"\n"
        L"else echo 'no known package manager'; false\n"
        L"fi && " + have, distro, 600000);
    if (r.success()) return true;
    msg = trf(S_OP_TOOLS_FAILED, package.c_str(), distro.c_str(), failureText(r).c_str());
    return false;
}

bool Operations::connect(const DiskInfo& disk, const PartitionInfo& part, const MountOptions& o, std::wstring& msg) {
    std::lock_guard<std::mutex> op(m_opMtx);
    if (disk.isSystem || disk.isBoot) { msg = tr(S_SYSTEM_DISK_BLOCKED); return false; }
    for (auto& m : mounted())
        if (m.distro == o.distro && m.mountPoint == o.mountPoint) {
            msg = trf(S_MOUNT_POINT_IN_USE, o.mountPoint.c_str());
            return false;
        }

    std::wstring drives;
    for (auto& p : disk.partitions) if (!p.letter.empty()) drives += (drives.empty() ? L"" : L", ") + p.letter + L":";
    if (!drives.empty() && !disk.isOffline && !m_attached.count(disk.number) &&
        !confirm(trf(S_DISK_LEAVES_WINDOWS, drives.c_str()), false)) {
        msg.clear();
        return false;
    }

    const std::wstring base = attachDisk(disk, o.distro, msg);
    if (base.empty()) return false;

    MountedVolume v;
    v.distro = o.distro;
    v.readOnly = o.readOnly;
    v.diskNumber = disk.number;
    v.partOffset = part.offset;
    const std::wstring dev = part.number ? partitionDevice(base, part.offset, o.distro) : L"/dev/" + base;
    bool ok = false;
    if (dev.empty()) msg = tr(S_DEVICE_NOT_FOUND);
    else ok = mountDevice(dev, o.mountPoint, o.type, v, msg);

    if (!ok) {
        std::wstring release;
        if (!releaseDisk(disk.number, release)) msg += (msg.empty() ? L"" : L"\n\n") + release;
    }
    return ok;
}

static std::wstring mountOptions(const std::wstring& fs, bool readOnly, const std::wstring& uid) {
    std::wstring o = readOnly ? L"ro" : L"rw";
    // After an unclean shutdown even a read-only mount replays the journal, and that is a write
    if (readOnly && (fs == L"ext4" || fs == L"ext3")) o += L",noload";
    if (readOnly && fs == L"xfs") o += L",norecovery";
    if (readOnly && fs == L"btrfs") o += L",rescue=nologreplay";
    // Without owners of their own the files would all be root's, and Explorer comes as the default user
    if (!uid.empty()) o += L",uid=" + uid;
    return o;
}

bool Operations::mountDevice(const std::wstring& device, const std::wstring& mountPoint, const std::wstring& type,
                             MountedVolume v, std::wstring& msg) {
    std::wstring fs = type.empty() ? detectType(device, v.distro) : type;
    if (!fs.empty()) v.type += (v.type.empty() ? L"" : L" + ") + fs;
    if (fs == L"luks") return mountLuks(device, mountPoint, v, msg);
    if (fs == L"lvm") return mountLvm(device, mountPoint, v, msg);

    constexpr int kNotEmpty = 99;
    const std::wstring dir = q(mountPoint);
    const std::wstring uid = fs == L"ntfs" || fs == L"exfat" || fs == L"vfat" ? bridge.defaultUid(v.distro) : L"";
    auto mount = [&](const std::wstring& driver, bool readOnly) {
        return bridge.runWSL(L"mkdir -p " + dir + L" && { [ -z \"$(ls -A " + dir + L")\" ] || exit " + std::to_wstring(kNotEmpty) +
                             L"; } && mount" + (driver.empty() ? L"" : L" -t " + q(driver)) + L" -o " +
                             mountOptions(fs, readOnly, uid) + L" " + q(device) + L" " + dir, v.distro);
    };
    auto r = mount(fs == L"ntfs" ? L"ntfs3" : fs, v.readOnly);
    if (r.exitCode == kNotEmpty) { msg = trf(S_OP_FOLDER_NOT_EMPTY, mountPoint.c_str()); return false; }
    msg = trf(S_OP_MOUNTED_AT, mountPoint.c_str());
    if (!r.success() && fs == L"ntfs") {
        // Kernels without ntfs3 still have the old driver, which only reads
        auto old = mount(L"ntfs", true);
        if (old.success()) {
            r = old;
            if (!v.readOnly) msg = tr(S_OP_NTFS_FALLBACK);
            v.readOnly = true;
        }
    }
    if (!r.success()) { msg = trf(S_OP_MOUNT_ERROR, failureText(r).c_str()); return false; }

    v.mountPoint = mountPoint;
    // WSL stops a distribution nothing runs in, and the mounts go with it. This waits
    // for the volume to be unmounted and then ends by itself.
    bridge.startDetached(L"while grep -qF " + q(L" " + mountPoint + L" ") + L" /proc/mounts; do sleep 5; done", v.distro);
    std::lock_guard<std::mutex> lk(m_mtx);
    m_mounted.push_back(v);
    return true;
}

bool Operations::mountLuks(const std::wstring& device, const std::wstring& mountPoint, MountedVolume v, std::wstring& msg) {
    if (!ensureTool(L"cryptsetup", L"cryptsetup", v.distro, msg)) return false;
    auto id = bridge.runWSL(L"cryptsetup luksUUID " + q(device), v.distro);
    if (!id.success()) { msg = trf(S_OP_CRYPTSETUP_ERROR, failureText(id).c_str()); return false; }
    // Named after the container, so that one left open is never taken for another
    const std::wstring name = L"luks-" + lastLine(id.output);
    const std::wstring close = L"cryptsetup luksClose " + q(name);
    bridge.runWSL(L"[ ! -e /dev/mapper/" + name + L" ] || " + close, v.distro);

    for (bool retry = false;; retry = true) {
        std::string key;
        if (!askKey(retry, key)) { msg.clear(); return false; }
        auto r = bridge.runWSL(L"cryptsetup luksOpen --key-file=- " + q(device) + L" " + q(name), v.distro, kTimeLimit, key);
        SecureZeroMemory(key.data(), key.size());
        if (r.success()) break;
        if (r.exitCode == 2) continue;  // cryptsetup: no key available with this passphrase
        msg = trf(S_OP_CRYPTSETUP_ERROR, failureText(r).c_str());
        return false;
    }
    v.closeCmds.insert(v.closeCmds.begin(), close);
    if (mountDevice(L"/dev/mapper/" + name, mountPoint, L"", v, msg)) return true;
    bridge.runWSL(close, v.distro);
    return false;
}

bool Operations::mountLvm(const std::wstring& device, const std::wstring& mountPoint, MountedVolume v, std::wstring& msg) {
    if (!ensureTool(L"vgchange", L"lvm2", v.distro, msg)) return false;
    const std::wstring vg = lastLine(bridge.runWSL(
        L"pvscan --cache >/dev/null 2>&1; pvs --noheadings -o vg_name " + q(device) + L" 2>/dev/null", v.distro).output);
    if (vg.empty()) { msg = tr(S_OP_VG_NOT_FOUND); return false; }

    const std::wstring close = L"vgchange -an " + q(vg);
    auto r = bridge.runWSL(L"vgchange -ay " + q(vg) + L" >/dev/null 2>&1; vgscan --mknodes >/dev/null 2>&1;"
                           L" lvs --noheadings --separator '|' -o lv_name,lv_dm_path " + q(vg) + L" 2>/dev/null",
                           v.distro);
    struct LV { std::wstring name, path, fs; };
    std::vector<LV> lvs;
    for (auto& line : split(r.output, L'\n')) {
        auto f = split(trimmed(line), L'|');
        if (f.size() < 2) continue;
        const std::wstring fs = detectType(f[1], v.distro);
        if (fs != L"swap") lvs.push_back({f[0], f[1], fs});
    }
    v.closeCmds.insert(v.closeCmds.begin(), close);

    int ok = 0;
    msg = tr(S_OP_LV_NOT_FOUND);
    for (auto& lv : lvs)
        if (mountDevice(lv.path, lvs.size() > 1 ? mountPoint + L"/" + lv.name : mountPoint, lv.fs, v, msg)) ok++;
    if (ok == 0) { bridge.runWSL(close, v.distro); return false; }
    if (lvs.size() > 1) msg = trf(S_OP_LV_MOUNTED, ok, (int)lvs.size());
    return true;
}

// ── Mounted volumes ──────────────────────────────────────

std::vector<MountedVolume> Operations::mounted() const {
    std::lock_guard<std::mutex> lk(m_mtx);
    return m_mounted;
}

// Prints a line for parseMountLine() per mounted block device. The layers
// are followed down through sysfs, so volumes left by an earlier run close properly.
static const wchar_t* const kListMounts = LR"sh(while read -r src mp fs opts rest; do
  case $src in /dev/loop*) continue ;; /dev/*) ;; *) continue ;; esac
  n=${src##*/}; p=/sys/class/block/$n
  if [ ! -e $p ]; then
    for d in /sys/block/dm-*; do [ "$(cat $d/dm/name 2>/dev/null)" = "$n" ] && p=$d; done
  fi
  layers=
  while [ -d $p/dm ]; do
    layers="$layers $(cut -d- -f1 $p/dm/uuid):$(cat $p/dm/name)"
    set -- $p/slaves/*; [ -e "$1" ] || break
    p=/sys/class/block/${1##*/}
  done
  start=0; b=${p##*/}
  if [ -f $p/partition ]; then start=$(cat $p/start); b=$(readlink -f $p); b=${b%/*}; b=${b##*/}; fi
  echo "$mp|$fs|$opts|$b|$start|$layers"
done < /proc/mounts)sh";

int Operations::syncMounts(std::vector<DiskInfo>& disks) {
    std::lock_guard<std::mutex> op(m_opMtx);
    auto old = mounted();
    // A disk that was pulled out leaves its number to the next one, but not its volumes
    for (auto& d : disks) {
        auto a = m_attached.find(d.number);
        if (a == m_attached.end() || d.instanceId.empty() || a->second.instanceId == d.instanceId) continue;
        m_attached.erase(a);
        for (auto& v : old) if (v.diskNumber == d.number) v.diskNumber = -1;
    }
    std::vector<MountedVolume> now;
    int added = 0;
    bool looked = false;
    for (auto& distro : bridge.getRunningDistros()) {
        if (WSLBridge::isDockerDistro(distro)) continue;
        if (!looked) findAttached(disks, distro);  // the devices are the same in all of them
        looked = true;
        auto r = bridge.runWSL(kListMounts, distro);
        if (!r.success()) {  // no answer is not the same as no mounts
            for (auto& v : old) if (v.distro == distro) now.push_back(v);
            continue;
        }
        for (auto& line : split(r.output, L'\n')) {
            MountedVolume v;
            std::wstring base;
            if (!parseMountLine(trimmed(line), v, base)) continue;
            v.distro = distro;
            auto known = std::find_if(old.begin(), old.end(), [&](const MountedVolume& o) {
                return o.distro == distro && o.mountPoint == v.mountPoint;
            });
            if (known != old.end() && known->diskNumber >= 0) { now.push_back(*known); continue; }
            for (auto& [number, a] : m_attached) if (a.device == base) v.diskNumber = number;
            // Everything on a disk from Windows counts. Of the rest, only /mnt can be ours:
            // the others belong to WSL itself.
            const bool shared = v.mountPoint.rfind(L"/mnt/wsl", 0) == 0;
            if (v.diskNumber < 0 && known == old.end() && (shared || v.mountPoint.rfind(L"/mnt/", 0) != 0)) continue;
            // What is mounted under /mnt/wsl shows up in every distribution
            if (shared && std::any_of(now.begin(), now.end(), [&](const MountedVolume& m) { return m.mountPoint == v.mountPoint; })) continue;
            now.push_back(v);
            if (known == old.end()) added++;
        }
    }
    std::lock_guard<std::mutex> lk(m_mtx);
    m_mounted = std::move(now);
    return added;
}

// An Explorer window looking at the volume keeps it busy
static void closeExplorerWindows(WSLBridge& bridge, const std::wstring& path) {
    std::wstring p;
    for (wchar_t c : path) { p += c; if (c == L'\'') p += c; }
    bridge.runPowerShell(
        L"$p='" + p + L"'; (New-Object -ComObject Shell.Application).Windows() | ForEach-Object { try {"
        L" $w=$_.Document.Folder.Self.Path;"
        L" if ($w -eq $p -or $w.StartsWith($p + '\\', 'OrdinalIgnoreCase')) { $_.Quit() } } catch {} }", 10000);
}

bool Operations::disconnectOne(const std::wstring& distro, const std::wstring& mountPoint, std::wstring& msg) {
    MountedVolume v;
    for (auto& m : mounted()) if (m.distro == distro && m.mountPoint == mountPoint) v = m;
    if (v.mountPoint.empty()) return true;

    // Never lazily (umount -l): that reports success while files are still being written
    std::wstring umount = L"umount " + q(mountPoint);
    if (mountPoint.rfind(L"/mnt/disk", 0) == 0)  // a folder of our own making, removed unless something is in it
        umount += L" && { cd /mnt && rmdir -p " + q(mountPoint.substr(5)) + L" 2>/dev/null; true; }";
    constexpr int kFlushMs = 30 * 60 * 1000;     // everything still in memory goes to the drive first
    auto r = bridge.runWSL(umount, distro, kFlushMs);
    if (!r.success() && !r.timedOut) {
        closeExplorerWindows(bridge, uncPath(distro, mountPoint));
        for (int i = 0; i < 4 && !r.success() && !r.timedOut; i++) {
            Sleep(700);
            r = bridge.runWSL(umount, distro, kFlushMs);
        }
    }
    if (r.timedOut) { msg = failureText(r); return false; }
    // grep answers 1 when there is no such line: the volume went away without us
    if (!r.success() && bridge.runWSL(L"grep -qF " + q(L" " + mountPoint + L" ") + L" /proc/mounts", distro).exitCode != 1) {
        msg = trf(S_OP_UMOUNT_BUSY, mountPoint.c_str());
        return false;
    }
    {
        std::lock_guard<std::mutex> lk(m_mtx);
        m_mounted.erase(std::remove_if(m_mounted.begin(), m_mounted.end(), [&](const MountedVolume& m) {
            return m.distro == distro && m.mountPoint == mountPoint;
        }), m_mounted.end());
    }

    const auto rest = mounted();
    for (auto& cmd : v.closeCmds) {
        // A volume group or container shared with another mounted volume stays open
        const bool shared = std::any_of(rest.begin(), rest.end(), [&](const MountedVolume& m) {
            return std::find(m.closeCmds.begin(), m.closeCmds.end(), cmd) != m.closeCmds.end();
        });
        if (shared) continue;
        CommandResult c;
        for (int i = 0; i < 4 && !c.success(); i++) {
            if (i) Sleep(500);
            c = bridge.runWSL(cmd, distro);
        }
        if (!c.success()) { msg = trf(S_OP_CLOSE_FAILED, failureText(c).c_str()); return false; }
    }
    if (!releaseDisk(v.diskNumber, msg)) return false;
    msg = tr(S_OP_VOL_UNMOUNTED);
    return true;
}

bool Operations::disconnect(const std::wstring& distro, const std::wstring& mountPoint, std::wstring& msg) {
    std::lock_guard<std::mutex> op(m_opMtx);
    return disconnectOne(distro, mountPoint, msg);
}

bool Operations::disconnectAll(std::wstring& msg) {
    std::lock_guard<std::mutex> op(m_opMtx);
    bool ok = true;
    std::wstring failures;
    for (auto& v : mounted()) {
        if (disconnectOne(v.distro, v.mountPoint, msg)) continue;
        ok = false;
        failures += (failures.empty() ? L"" : L"\n") + msg;
    }
    if (!ok) msg = failures;
    return ok;
}

bool Operations::eject(const DiskInfo& disk, std::wstring& msg) {
    std::lock_guard<std::mutex> op(m_opMtx);
    for (auto& v : mounted())
        if (v.diskNumber == disk.number && !disconnectOne(v.distro, v.mountPoint, msg)) return false;
    if (m_attached.count(disk.number) && !releaseDisk(disk.number, msg)) return false;

    std::wstring id = disk.instanceId;
    for (int i = 0; i < 5; i++) {  // Windows needs a moment to take the disk back
        if (i) Sleep(700);
        DEVINST dev, parent;
        if (CM_Locate_DevNodeW(&dev, id.data(), CM_LOCATE_DEVNODE_NORMAL) != CR_SUCCESS ||
            CM_Get_Parent(&parent, dev, 0) != CR_SUCCESS)
            continue;
        PNP_VETO_TYPE veto = PNP_VetoTypeUnknown;
        wchar_t by[MAX_PATH] = {};
        if (CM_Request_Device_EjectW(parent, &veto, by, MAX_PATH, 0) == CR_SUCCESS && veto == PNP_VetoTypeUnknown) {
            msg = tr(S_OP_EJECTED);
            return true;
        }
        bridge.note(L"! eject refused, veto type " + std::to_wstring((int)veto) + L" by " + by);
    }
    msg = tr(S_OP_EJECT_FAILED);
    return false;
}

void Operations::openInExplorer(const std::wstring& distro, const std::wstring& mountPoint) {
    ShellExecuteW(nullptr, L"explore", uncPath(distro, mountPoint).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

// ── VHDX compaction ──────────────────────────────────────

static uint64_t fileSizeOf(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad)) return 0;
    return ((uint64_t)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
}

std::vector<WSLImage> Operations::getWSLImages() {
    std::vector<WSLImage> images;
    auto add = [&](const std::wstring& name, const std::wstring& path, const std::wstring& distro, const std::wstring& trim) {
        const uint64_t size = fileSizeOf(path);
        if (size) images.push_back({name, path, size, distro, trim});
    };
    HKEY root;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Lxss", 0, KEY_READ, &root) != ERROR_SUCCESS)
        return images;
    wchar_t sub[256];
    DWORD len = 256;
    for (DWORD i = 0; RegEnumKeyExW(root, i, sub, &len, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS; i++, len = 256) {
        auto value = [&](const wchar_t* name) -> std::wstring {
            wchar_t buf[1024];
            DWORD size = sizeof(buf);
            return RegGetValueW(root, sub, name, RRF_RT_REG_SZ, nullptr, buf, &size) == ERROR_SUCCESS ? buf : L"";
        };
        const std::wstring name = value(L"DistributionName");
        std::wstring dir = value(L"BasePath"), file = value(L"VhdFileName");
        if (name.empty() || dir.empty()) continue;
        if (dir.rfind(L"\\\\?\\", 0) == 0) dir.erase(0, 4);
        add(name, dir + L"\\" + (file.empty() ? L"ext4.vhdx" : file), name, L"/");
        // Docker keeps images and volumes in a disk of its own, next to its distribution
        if (WSLBridge::isDockerDistro(name))
            add(L"Docker: images, volumes", dir.substr(0, dir.rfind(L'\\')) + L"\\disk\\docker_data.vhdx",
                name, L"/mnt/docker-desktop-disk");
    }
    RegCloseKey(root);
    std::sort(images.begin(), images.end(), [](const WSLImage& a, const WSLImage& b) { return a.sizeBytes > b.sizeBytes; });
    return images;
}

CommandResult Operations::runDiskpart(const std::wstring& script) {
    // Unique temp name so a local user can't pre-place/redirect the script
    wchar_t dir[MAX_PATH], path[MAX_PATH];
    GetTempPathW(MAX_PATH, dir);
    if (!GetTempFileNameW(dir, L"wpm", 0, path)) return {-1, L"", tr(S_OP_TEMP_FAILED)};
    // diskpart reads /s scripts in the system ANSI codepage
    const int n = WideCharToMultiByte(CP_ACP, 0, script.c_str(), (int)script.size(), nullptr, 0, nullptr, nullptr);
    std::string ansi(n, 0);
    WideCharToMultiByte(CP_ACP, 0, script.c_str(), (int)script.size(), ansi.data(), n, nullptr, nullptr);
    HANDLE h = CreateFileW(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    DWORD size = 0;
    if (h != INVALID_HANDLE_VALUE) {
        WriteFile(h, ansi.data(), (DWORD)ansi.size(), &size, nullptr);
        CloseHandle(h);
    }
    // Held open against changes and read back: diskpart runs elevated, the folder is not protected
    h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    std::string back(ansi.size() + 1, 0);
    CommandResult r{-1, L"", tr(S_OP_TEMP_FAILED)};
    if (h != INVALID_HANDLE_VALUE && ReadFile(h, back.data(), (DWORD)back.size(), &size, nullptr) && back.substr(0, size) == ansi)
        r = bridge.RunProcess(WSLBridge::SysExe(L"diskpart.exe") + L" /s \"" + path + L"\"", kNoTimeLimit, "", OutEnc::OEM, true);
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    DeleteFileW(path);
    return r;
}

bool Operations::compact(const WSLImage& img, std::wstring& msg) {
    // Something may have been connected since the last look, by hand for one
    std::vector<DiskInfo> disks;
    getPhysicalDisks(disks);
    syncMounts(disks);
    if (!mounted().empty()) { msg = tr(S_COMPACT_NEED_UNMOUNT); return false; }

    std::lock_guard<std::mutex> op(m_opMtx);
    const DWORD attributes = GetFileAttributesW(img.vhdxPath.c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_SPARSE_FILE)) {
        msg = tr(S_COMPACT_SPARSE);
        return false;
    }
    const auto running = bridge.getRunningDistros();
    auto isRunning = [&](const std::wstring& d) { return std::find(running.begin(), running.end(), d) != running.end(); };
    if (std::any_of(running.begin(), running.end(), WSLBridge::isDockerDistro) && !confirm(tr(S_COMPACT_DOCKER), true)) {
        msg.clear();
        return false;
    }
    const uint64_t before = fileSizeOf(img.vhdxPath);
    if (before == 0) { msg = trf(S_OP_VHDX_MISSING, img.vhdxPath.c_str()); return false; }

    // Tells the image which blocks are free. Filling the free space with zeros would do
    // it too, but the image may be declared far larger than the Windows drive it is on.
    // Docker is not started just for this.
    if (!WSLBridge::isDockerDistro(img.distro) || isRunning(img.distro)) {
        bridge.note(L"=== Compact 1/3: trimming free space inside " + img.distro);
        bridge.runWSL(L"fstrim " + q(img.trimPath), img.distro, 600000);
    }

    bridge.note(L"=== Compact 2/3: shutting down WSL");
    if (!bridge.runWslExe(L"--shutdown").success()) { msg = tr(S_OP_SHUTDOWN_FAILED); return false; }
    m_attached.clear();
    Sleep(3000); // give the utility VM time to release the file

    bridge.note(L"=== Compact 3/3: diskpart compact vdisk");
    const std::wstring select = L"select vdisk file=\"" + img.vhdxPath + L"\"\r\n";
    auto r = runDiskpart(select + L"attach vdisk readonly\r\ncompact vdisk\r\ndetach vdisk\r\n");
    if (!r.success()) {
        runDiskpart(select + L"detach vdisk\r\n");  // the script stops at the first error
        msg = trf(S_OP_DISKPART_FAILED, failureText(r).c_str());
        return false;
    }
    const uint64_t after = fileSizeOf(img.vhdxPath);
    msg = trf(S_OP_COMPACTED, FormatSize(before).c_str(), FormatSize(after).c_str(),
              FormatSize(before > after ? before - after : 0).c_str());
    return true;
}
