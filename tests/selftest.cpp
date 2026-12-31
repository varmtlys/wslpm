// Self-check for the translation table, the theme modes, the stored preferences and
// the parsing in operations.cpp, and for starting processes, with cmd.exe in place of WSL.
// Build & run:
//   cl /nologo /std:c++17 /utf-8 /EHsc /DUNICODE /D_UNICODE /I src tests\selftest.cpp
//       src\i18n.cpp src\theme.cpp src\operations.cpp src\wsl_bridge.cpp /Fe:build\selftest.exe
//       /link user32.lib gdi32.lib uxtheme.lib dwmapi.lib advapi32.lib shell32.lib crypt32.lib cfgmgr32.lib
#undef NDEBUG  // the checks are asserts, and a release build would drop them
#include "i18n.h"
#include "operations.h"
#include "prefs.h"
#include "theme.h"

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static std::wstring fsWith(size_t offset, const char* magic, size_t len) {
    std::vector<unsigned char> b(68 * 1024);
    memcpy(b.data() + offset, magic, len);
    return fsFromBytes(b.data(), b.size());
}

static void testParsing() {
    // ── what is on a partition ──
    assert(fsWith(0, "LUKS\xba\xbe", 6) == L"luks");
    assert(fsWith(512, "LABELONE", 8) == L"lvm");
    assert(fsWith(1080, "\x53\xef", 2) == L"ext4");
    assert(fsWith(0, "XFSB", 4) == L"xfs");
    assert(fsWith(0x10040, "_BHRfS_M", 8) == L"btrfs");
    assert(fsWith(3, "NTFS    ", 8) == L"ntfs");
    assert(fsWith(82, "FAT32   ", 8) == L"vfat");
    assert(fsWith(4086, "SWAPSPACE2", 10) == L"swap");
    assert(fsWith(0, "", 0).empty());
    assert(fsFromBytes((const unsigned char*)"LUKS", 4).empty());  // a short read

    assert(fsFromBlkid(L"/dev/sde: UUID=\"d37e\" TYPE=\"ext4\"\n") == L"ext4");
    assert(fsFromBlkid(L"/dev/sdf1: SEC_TYPE=\"msdos\" UUID=\"1\" TYPE=\"vfat\" PARTUUID=\"2\"") == L"vfat");
    assert(fsFromBlkid(L"/dev/sdf: PTTYPE=\"gpt\"").empty());
    assert(fsFromBlkid(L"/dev/sdf2: UUID=\"1\" TYPE=\"crypto_LUKS\"") == L"luks");
    assert(fsFromBlkid(L" TYPE=\"LVM2_member\"") == L"lvm");

    assert(fsFromBlkid(L"/dev/sdf1: PARTLABEL=\"boot\" TYPE=\"ext4\"") == L"ext4");
    assert(blkidValue(L"/dev/sdf1: PARTLABEL=\"boot\" LABEL=\"my files\" TYPE=\"ext4\"", L"LABEL") == L"my files");
    assert(blkidValue(L"/dev/sdf1: PARTLABEL=\"boot\" TYPE=\"ext4\"", L"LABEL").empty());

    // ── labels ──
    std::vector<unsigned char> b(68 * 1024);
    auto put = [&](size_t at, const char* text) { std::fill(b.begin(), b.end(), 0); memcpy(b.data() + at, text, strlen(text)); };
    put(1024 + 120, "sixteen letters!and more");
    assert(labelFromBytes(L"ext4", b.data(), b.size()) == L"sixteen letters!");
    put(108, "\xd0\x94\xd0\xb8\xd1\x81\xd0\xba");
    assert(labelFromBytes(L"xfs", b.data(), b.size()) == L"Диск");
    put(0x10000 + 299, "pool");
    assert(labelFromBytes(L"btrfs", b.data(), b.size()) == L"pool" && labelFromBytes(L"btrfs", b.data(), 512).empty());
    put(24, "vault");
    assert(labelFromBytes(L"luks", b.data(), b.size()).empty());  // the first version of the header
    b[7] = 2;
    assert(labelFromBytes(L"luks", b.data(), b.size()) == L"vault");
    assert(labelFromBytes(L"vfat", b.data(), b.size()).empty());

    // ── names ──
    assert(cleanMountPoint(L"/mnt//data/./x/") == L"/mnt/data/x" && cleanMountPoint(L"/mnt/.hidden") == L"/mnt/.hidden");
    for (auto bad : {L"", L"/", L"//", L"mnt/x", L"/mnt/../etc", L"/mnt/a b", L"/mnt/a'b", L"/mnt\\x"}) assert(cleanMountPoint(bad).empty());
    assert(instanceIdFromPath(L"\\\\?\\usbstor#disk&ven_x&prod_y#123&0#{53f56307-b6bf-11d0-94f2-00a0c91efb8b}")
           == L"usbstor\\disk&ven_x&prod_y\\123&0");
    assert(instanceIdFromPath(L"").empty());
    assert(vgFromMapperName(L"vg-root") == L"vg");
    assert(vgFromMapperName(L"my--vg-my--root") == L"my-vg");
    assert(vgFromMapperName(L"plain").empty());

    // ── which device is the disk that was just attached ──
    const uint64_t GB = 1ull << 30;
    const std::map<std::wstring, uint64_t> before = {{L"sda", GB}, {L"sdb", 8 * GB}};
    auto after = before;
    assert(pickDevice(before, after, 8 * GB, true).empty());      // not there yet
    after[L"sdf"] = 8 * GB;
    assert(pickDevice(before, after, 8 * GB, true) == L"sdf");    // the new one, not its twin
    assert(pickDevice(before, after, 8 * GB, false).empty());     // twins: refuse to guess
    assert(pickDevice(before, before, 8 * GB, false) == L"sdb");
    after[L"sdg"] = 4 * GB;
    assert(pickDevice(before, after, 8 * GB, true) == L"sdf");    // two appeared at once

    // ── volumes left mounted by an earlier run ──
    MountedVolume v;
    std::wstring base;
    assert(parseMountLine(L"/mnt/disk1p2|ext4|ro,relatime|sdf|2048| LVM:my--vg-root CRYPT:luks-ab-cd", v, base));
    assert(v.mountPoint == L"/mnt/disk1p2" && v.type == L"luks + lvm + ext4" && v.readOnly);
    assert(base == L"sdf" && v.partOffset == 1048576);
    assert(v.closeCmds.size() == 2);                              // the group before its container
    assert(v.closeCmds[0] == L"vgchange -an 'my-vg'" && v.closeCmds[1] == L"cryptsetup luksClose 'luks-ab-cd'");
    assert(parseMountLine(L"/mnt/x|xfs|rw,relatime|sdf|0|", v, base) && !v.readOnly && v.closeCmds.empty());
    assert(!parseMountLine(L"", v, base) && !parseMountLine(L"/mnt/x|xfs|rw|sdf||", v, base));
}

static void testBridge() {
    const auto d = WSLBridge::parseDistros(L"  NAME              STATE           VERSION\r\n* Alpine            Running         2\r\n"
                                           L"  Old               Stopped         1\r\n  docker-desktop    Stopped         2\r\n");
    assert(d.size() == 2 && d[0].first == L"Alpine" && d[0].second);
    assert(d[1].first == L"docker-desktop" && !d[1].second);
    assert(WSLBridge::parseDistros(L"There are no running distributions.\r\n").empty());

    // The time limit also stops what the process has started, and holds while it reads nothing
    WSLBridge b;
    const ULONGLONG start = GetTickCount64();
    const auto r = b.RunProcess(WSLBridge::SysExe(L"cmd.exe") + L" /c ping -n 20 127.0.0.1", 1000, std::string(4 << 20, 'x'));
    assert(r.timedOut && !r.success() && GetTickCount64() - start < 8000);
    const auto e = b.RunProcess(WSLBridge::SysExe(L"cmd.exe") + L" /c echo %WSL_DISABLE_WARNINGS%& exit 3");
    assert(e.exitCode == 3 && !e.timedOut && e.output == L"1\r\n");
    const auto p = b.runPowerShell(L"(Get-Command Get-Disk).Module.ModuleBase; $env:PSModulePath");
    assert(p.output.find(L"Documents") == std::wstring::npos && p.output.find(L"\\Modules\\Storage") != std::wstring::npos);
}

int main() {
    testParsing();
    testBridge();

    // ── i18n ──
    // The number of strings is checked by the compiler; here, that none is empty and that
    // each takes the same arguments as in English: a mismatch would crash trf().
    auto arguments = [](const wchar_t* t) {
        std::wstring found;
        for (; *t; t++) if (*t == L'%') found += *++t;
        return found;
    };
    std::vector<std::wstring> expected;
    setLanguage(L"en");
    for (int id = 0; id < S_COUNT; id++) expected.push_back(arguments(tr((Str)id)));
    for (size_t i = 1; languageCode(i); i++) {
        setLanguage(languageCode(i));
        assert(language() == languageCode(i) && *languageName(i));
        assert(rtl() == (language() == L"ar"));
        for (int id = 0; id < S_COUNT; id++) assert(*tr((Str)id) && arguments(tr((Str)id)) == expected[id]);
    }
    assert(std::wstring(languageCode(0)) == L"auto" && languageCode(20) && !languageCode(21));
    setLanguage(L"en");
    assert(language() == L"en");
    setLanguage(L"nonsense");           // unknown code falls back to the system one
    assert(language() == L"auto");
    setLanguage(L"ru");
    assert(std::wstring(tr(S_SETTINGS)) == L"Настройки");
    setLanguage(L"ar");                 // the path keeps its own direction
    assert(trf(S_OP_MOUNTED_AT, L"/mnt/data").find(L"\u200E/mnt/data\u200E") != std::wstring::npos);

    // format strings keep their arguments
    setLanguage(L"en");
    assert(trf(S_NOTE_HIDDEN, 3) == L"Service partitions: 3");
    assert(trf(S_OP_MOUNTED_AT, L"/mnt/data") == L"Volume connected at /mnt/data");
    assert(trf(S_OP_LV_MOUNTED, 2, 5) == L"Mounted 2 of 5 logical volumes");

    // ── theme ──
    Theme::setMode(L"dark");
    assert(Theme::mode() == L"dark" && Theme::dark());
    const COLORREF darkWindow = Theme::palette().window;
    HBRUSH darkBrush = Theme::windowBrush();
    assert(darkBrush);

    Theme::setMode(L"light");
    assert(Theme::mode() == L"light" && !Theme::dark());
    assert(Theme::palette().window != darkWindow);
    assert(Theme::windowBrush() != darkBrush);  // brushes rebuilt on a mode change

    Theme::setMode(L"whatever");                // unknown mode means "system"
    assert(Theme::mode() == L"system");
    assert(Theme::surfaceBrush() && Theme::toolbarBrush());
    assert(Theme::textWidth((HFONT)GetStockObject(DEFAULT_GUI_FONT), L"wslpm") > 0);
    assert(Theme::modeName(0) && *Theme::modeName(0));

    // ── prefs round trip ──
    const std::wstring lang = Prefs::read(L"Language", L"auto");
    const std::wstring theme = Prefs::read(L"Theme", L"system");
    setLanguage(L"ja");
    Theme::setMode(L"dark");
    Prefs::save();
    setLanguage(L"en");
    Theme::setMode(L"light");
    Prefs::load();
    assert(language() == L"ja" && Theme::mode() == L"dark");
    Prefs::write(L"Language", lang);
    Prefs::write(L"Theme", theme);

    puts("selftest OK");
    return 0;
}
