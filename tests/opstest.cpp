// Connecting and disconnecting against a pretend WSL: this file stands in for
// wsl_bridge.cpp, so no process is started and no disk is touched.
// Build & run:
//   cl /nologo /std:c++17 /utf-8 /EHsc /DUNICODE /D_UNICODE /I src tests\opstest.cpp
//       src\operations.cpp src\i18n.cpp /Fe:build\opstest.exe
//       /link user32.lib advapi32.lib shell32.lib cfgmgr32.lib
#undef NDEBUG  // the checks are asserts, and a release build would drop them
#include "i18n.h"
#include "operations.h"

#include <cassert>
#include <cstdio>
#include <set>

// ── The pretend machine ──────────────────────────────────

struct Fake {
    std::map<std::wstring, uint64_t> devices = {{L"sda", 1ull << 30}};
    std::map<std::wstring, std::wstring> types;   // device path -> blkid type
    std::set<std::wstring> tools = {L"cryptsetup", L"vgchange"};
    std::string passphrase = "secret";
    std::wstring running = L"Debian\r\n";
    bool alreadyAttached = false, busy = false, mountFails = false;
    std::vector<std::wstring> done;               // state changing commands, in order
    std::set<std::wstring> mounts = {L"/", L"/mnt/wslg/distro"};  // these two are always there

    bool did(const std::wstring& what) const {
        for (auto& c : done) if (c.find(what) != std::wstring::npos) return true;
        return false;
    }
} fake;

static bool has(const std::wstring& s, const wchar_t* what) { return s.find(what) != std::wstring::npos; }
static CommandResult res(int code, const std::wstring& out = L"") { return {code, out, L""}; }
static std::wstring quoted(const std::wstring& s, size_t n = 0) {  // the n-th 'argument'
    size_t a = s.find(L'\'');
    for (; n; n--) a = s.find(L'\'', s.find(L'\'', a + 1) + 1);
    return s.substr(a + 1, s.find(L'\'', a + 1) - a - 1);
}

CommandResult WSLBridge::runWSL(const std::wstring& s, const std::wstring& distro, int, const std::string& secret) {
    assert(distro == L"Debian");  // never anywhere else, Docker least of all
    if (has(s, L"in /sys/block/sd*")) {
        std::wstring out;
        for (auto& [n, b] : fake.devices) out += n + L" " + std::to_wstring(b / 512) + L"\n";
        return res(0, out);
    }
    if (has(s, L"$p/partition 2>"))  // what is on an attached disk
        return res(0, L"0 0 16777216 /dev/sdf: PTTYPE=\"gpt\" \n1 34 2014 \n2 2048 16000000 /dev/sdf2: LABEL=\"a b\" TYPE=\"ext4\" \n");
    if (s.rfind(L"for p in /sys/block/", 0) == 0) return res(0, has(s, L"= 2048 ]") ? L"sdf2\n" : L"");
    if (s.rfind(L"blkid ", 0) == 0) return res(0, L"x: TYPE=\"" + fake.types[quoted(s)] + L"\"\n");
    if (s.rfind(L"command -v ", 0) == 0) return res(fake.tools.count(s.substr(11, s.find(L' ', 11) - 11)) ? 0 : 1);
    if (has(s, L"has apt-get")) { fake.done.push_back(L"install"); fake.tools.insert(L"cryptsetup"); return res(0); }
    if (has(s, L"luksUUID")) return res(0, L"ab-cd\n");
    if (s.rfind(L"[ ! -e /dev/mapper/", 0) == 0) return res(0);
    if (has(s, L"luksOpen")) {
        assert(!has(s, L"secret"));
        if (secret != fake.passphrase) return res(2, L"No key available with this passphrase.\n");
        fake.done.push_back(L"luksOpen");
        return res(0);
    }
    if (s.rfind(L"pvscan", 0) == 0) return res(0, L"  vg\n");
    if (s.rfind(L"vgchange -ay", 0) == 0) return res(0, L"  root|/dev/mapper/vg-root\n  home|/dev/mapper/vg-home\n  swap|/dev/mapper/vg-swap\n");
    if (s.rfind(L"mkdir -p", 0) == 0) {
        if (fake.mountFails) return res(32, L"mount: wrong fs type\n");
        fake.done.push_back(s.substr(s.find(L"mount")));
        fake.mounts.insert(quoted(s));
        return res(0);
    }
    if (s.rfind(L"umount ", 0) == 0) {
        if (fake.busy) return res(32, L"target is busy\n");
        fake.done.push_back(s);
        fake.mounts.erase(quoted(s));
        return res(0);
    }
    if (s.rfind(L"grep -qF", 0) == 0) { auto m = quoted(s); return res(fake.mounts.count(m.substr(1, m.size() - 2)) ? 0 : 1); }
    if (has(s, L"luksClose") || has(s, L"vgchange -an")) { fake.done.push_back(s); return res(0); }
    if (has(s, L"/proc/mounts")) {
        std::wstring out;
        for (auto& m : fake.mounts) out += m + L"|ext4|ro,relatime|" + (m == L"/" || m == L"/mnt/wslg/distro" ? L"sda|0|\n" : L"sdf|2048|\n");
        return res(0, out);
    }
    wprintf(L"unexpected script: %s\n", s.c_str());
    assert(false);
    return res(1);
}

CommandResult WSLBridge::runWslExe(const std::wstring& args, int) {
    fake.done.push_back(args);
    if (args == L"--shutdown") assert(!"must not get this far");
    if (args.rfind(L"--mount", 0) == 0) {
        assert(has(args, L"--bare"));  // anything else mounts the partition read-write
        if (fake.alreadyAttached) return res(1, L"Wsl/Service/AttachDisk/WSL_E_DISK_ALREADY_ATTACHED");
        fake.devices[L"sdf"] = 8ull << 30;
    }
    if (args.rfind(L"--unmount", 0) == 0) fake.devices.erase(L"sdf");
    return res(0);
}

std::vector<std::wstring> WSLBridge::getRunningDistros() {
    return has(fake.running, L"docker") ? std::vector<std::wstring>{L"docker-desktop", L"Debian"} : std::vector<std::wstring>{L"Debian"};
}
WSLBridge::WSLBridge() {}
std::wstring WSLBridge::defaultUid(const std::wstring&) { return L"1000"; }
bool WSLBridge::isDockerDistro(const std::wstring& n) { return n.rfind(L"docker-desktop", 0) == 0; }
CommandResult WSLBridge::runPowerShell(const std::wstring&, int) { return res(0); }
CommandResult WSLBridge::RunProcess(const std::wstring&, int, const std::string&, OutEnc, bool) { assert(false); return res(1); }
void WSLBridge::startDetached(const std::wstring& s, const std::wstring&) { fake.done.push_back(L"keep " + s); }
std::wstring WSLBridge::SysExe(const std::wstring& p) { return p; }
void WSLBridge::log(const std::wstring&) {}

// ── Scenarios ────────────────────────────────────────────

static const wchar_t* const kRelease = L"--unmount \\\\.\\PHYSICALDRIVE1";

struct Bench {
    Operations ops;
    DiskInfo disk;
    PartitionInfo part;
    MountOptions o;
    std::wstring msg;
    std::vector<std::string> keys;  // answers to the password question, then cancel
    int asked = 0, confirms = 0;
    bool yes = true;
    Bench() {
        fake = Fake{};
        disk.number = 1; disk.sizeBytes = 8ull << 30;
        part.number = 2; part.offset = 2048 * 512;
        o.distro = L"Debian"; o.mountPoint = L"/mnt/disk1p2";
        ops.askKey = [this](bool retry, std::string& key) {
            assert(retry == (asked > 0));
            if (asked >= (int)keys.size()) return false;
            key = keys[asked++];
            return true;
        };
        ops.confirm = [this](const std::wstring&, bool) { confirms++; return yes; };
    }
    bool connect() { return ops.connect(disk, part, o, msg); }
    bool disconnect(const std::wstring& mp) { return ops.disconnect(L"Debian", mp, msg); }
};

int main() {
    setLanguage(L"en");
    {   // a plain volume: no questions, really read-only, and the disk goes back to Windows
        Bench b; fake.types[L"/dev/sdf2"] = L"ext4";
        assert(b.connect() && b.asked == 0 && b.confirms == 0);
        assert(fake.did(L"mount -t 'ext4' -o ro '/dev/sdf2' '/mnt/disk1p2'") && fake.did(L"keep while"));
        assert(b.ops.mounted().size() == 1 && b.ops.mounted()[0].readOnly);
        assert(!b.connect() && b.msg == L"Mount point /mnt/disk1p2 is already in use");
        assert(b.disconnect(L"/mnt/disk1p2") && fake.did(kRelease) && b.ops.mounted().empty());
    }
    {   // a busy volume stays connected, and nothing pretends otherwise
        Bench b; fake.types[L"/dev/sdf2"] = L"ext4";
        assert(b.connect());
        fake.busy = true;
        assert(!b.disconnect(L"/mnt/disk1p2") && has(b.msg, L"in use"));
        assert(!fake.did(kRelease) && b.ops.mounted().size() == 1);
        assert(!b.ops.eject(b.disk, b.msg) && !fake.did(kRelease));
        assert(!b.ops.disconnectAll(b.msg));
    }
    {   // LUKS with LVM inside: a second try at the password, both volumes, swap left out
        Bench b; b.keys = {"wrong", "secret"};
        fake.types = {{L"/dev/sdf2", L"crypto_LUKS"}, {L"/dev/mapper/luks-ab-cd", L"LVM2_member"},
                      {L"/dev/mapper/vg-root", L"ext4"}, {L"/dev/mapper/vg-home", L"xfs"}, {L"/dev/mapper/vg-swap", L"swap"}};
        assert(b.connect() && b.asked == 2);
        auto m = b.ops.mounted();
        assert(m.size() == 2 && m[0].type == L"luks + lvm + ext4" && m[1].mountPoint == L"/mnt/disk1p2/home");
        fake.done.clear();
        assert(b.disconnect(L"/mnt/disk1p2/root"));                 // the other one still needs the container
        assert(!fake.did(L"vgchange") && !fake.did(L"luksClose") && !fake.did(kRelease));
        assert(b.disconnect(L"/mnt/disk1p2/home"));
        assert(fake.done.size() == 5);                              // umount, umount, group, container, disk
        assert(has(fake.done[2], L"vgchange -an 'vg'") && has(fake.done[3], L"luksClose 'luks-ab-cd'") && fake.done[4] == kRelease);
    }
    {   // cancelling the password is not an error and leaves nothing attached
        Bench b; fake.types[L"/dev/sdf2"] = L"crypto_LUKS";
        assert(!b.connect() && b.msg.empty() && fake.did(kRelease));
    }
    {   // the container is closed again when what is inside does not mount
        Bench b; b.keys = {"secret"}; fake.mountFails = true;
        fake.types = {{L"/dev/sdf2", L"crypto_LUKS"}, {L"/dev/mapper/luks-ab-cd", L"ext4"}};
        assert(!b.connect() && has(b.msg, L"wrong fs type") && fake.did(L"luksClose") && fake.did(kRelease));
    }
    {   // a missing tool is offered; declining is a cancel
        Bench b; b.keys = {"secret"}; fake.tools.clear(); b.yes = false;
        fake.types = {{L"/dev/sdf2", L"crypto_LUKS"}, {L"/dev/mapper/luks-ab-cd", L"ext4"}};
        assert(!b.connect() && b.msg.empty() && !fake.did(L"install"));
        b.yes = true;
        assert(b.connect() && fake.did(L"install"));
    }
    {   // attached by someone else and there is a twin of the same size: refuse, touch nothing
        Bench b; fake.alreadyAttached = true;
        fake.devices[L"sdg"] = fake.devices[L"sdh"] = 8ull << 30;
        assert(!b.connect() && !fake.did(L"mount -t") && !fake.did(kRelease));
    }
    {   // a rescan keeps what is connected wherever it is, finds leftovers, drops what is gone
        Bench b; fake.types[L"/dev/sdf2"] = L"ext4"; b.o.mountPoint = L"/data/x"; b.disk.isOffline = true;
        std::vector<DiskInfo> disks = {b.disk};
        assert(b.connect() && b.ops.syncMounts(disks) == 0 && b.ops.mounted().size() == 1);
        fake.mounts.insert(L"/mnt/old");
        assert(b.ops.syncMounts(disks) == 1 && b.ops.mounted().size() == 2 && b.ops.mounted()[1].diskNumber == 1);
        fake.mounts.erase(L"/data/x");
        assert(b.ops.syncMounts(disks) == 0 && b.ops.mounted().size() == 1);
    }
    {   // the app was restarted: the volume is found again on its disk and partition
        Bench b; fake.devices[L"sdf"] = 8ull << 30; fake.mounts.insert(L"/mnt/disk1p2"); fake.mounts.insert(L"/media/usb");
        DiskInfo twin = b.disk; twin.number = 2;                    // the same size, but Windows has it
        b.disk.isOffline = true;
        std::vector<DiskInfo> disks = {twin, b.disk};
        assert(b.ops.syncMounts(disks) == 2 && disks[0].partitions.empty());
        for (auto& v : b.ops.mounted()) assert(v.diskNumber == 1 && v.partOffset == b.part.offset);
        assert(disks[1].partitions.size() == 2 && disks[1].partitions[1].fs == L"ext4");
        assert(disks[1].partitions[1].offset == b.part.offset && disks[1].partitions[1].sizeBytes == 16000000ull * 512);
        assert(b.disconnect(L"/mnt/disk1p2") && !fake.did(kRelease));  // the other mount still holds the disk
        assert(b.disconnect(L"/media/usb") && fake.did(kRelease));
    }
    {   // partitions Windows does see keep their numbers and only get their types
        Bench b; fake.devices[L"sdf"] = 8ull << 30; b.disk.isOffline = true; b.part.number = 7; b.disk.partitions = {b.part};
        std::vector<DiskInfo> disks = {b.disk};
        assert(b.ops.syncMounts(disks) == 0 && disks[0].partitions.size() == 1);
        assert(disks[0].partitions[0].number == 7 && disks[0].partitions[0].fs == L"ext4");
    }
    {   // two attached disks of one size: shown, but not pinned to either
        Bench b; fake.devices[L"sdf"] = fake.devices[L"sdg"] = 8ull << 30; fake.mounts.insert(L"/mnt/disk1p2");
        b.disk.isOffline = true; DiskInfo twin = b.disk; twin.number = 2;
        std::vector<DiskInfo> disks = {b.disk, twin};
        assert(b.ops.syncMounts(disks) == 1 && b.ops.mounted()[0].diskNumber == -1);
    }
    {   // the system disk never gets as far as wsl.exe
        Bench b; b.disk.isBoot = true;
        assert(!b.connect() && fake.done.empty());
    }
    {   // Docker is running: compaction asks first, and no means no
        Bench b; b.yes = false; fake.running = L"docker";
        assert(!b.ops.compact(WSLImage{}, b.msg) && b.msg.empty() && b.confirms == 1 && fake.done.empty());
    }
    puts("opstest OK");
    return 0;
}
