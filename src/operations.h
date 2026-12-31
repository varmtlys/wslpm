#pragma once
#include "wsl_bridge.h"
#include <vector>
#include <string>
#include <map>
#include <mutex>
#include <cstdint>
#include <functional>

// ── Data structures ──────────────────────────────────────

struct PartitionInfo {
    int number = 0;             // 0 stands for the entire disk
    uint64_t sizeBytes = 0;
    uint64_t offset = 0;
    std::wstring typeId;        // Get-Partition type: System, Reserved, Recovery, Basic, ...
    std::wstring letter;        // Windows drive letter, if any
    std::wstring fs;            // what fsFromBytes() found, empty when unknown
    std::wstring label;         // the name given to a Linux volume, if any
    bool isService() const;     // nothing in it for the user to open
};

struct DiskInfo {
    int number = 0;
    std::wstring model;
    uint64_t sizeBytes = 0;
    std::wstring busType;
    std::wstring instanceId;    // device instance, for ejecting
    bool isSystem = false;
    bool isBoot = false;
    bool isOffline = false;     // also while it is attached to WSL
    std::wstring fs, label;     // a filesystem or container without a partition table
    std::vector<PartitionInfo> partitions;
};

struct MountedVolume {
    std::wstring distro;
    std::wstring mountPoint;
    std::wstring type;          // every layer: "luks + lvm + ext4"
    bool readOnly = false;
    int diskNumber = -1;        // -1: the disk is not recognised
    uint64_t partOffset = 0;    // together with diskNumber: which partition
    std::vector<std::wstring> closeCmds;  // run after umount, innermost layer first
};

struct MountOptions {
    std::wstring distro;
    std::wstring mountPoint;
    std::wstring type;          // empty: detect
    bool readOnly = true;
};

struct WSLImage {
    std::wstring name;
    std::wstring vhdxPath;
    uint64_t sizeBytes = 0;
    std::wstring distro;        // where the image is mounted, and at which path
    std::wstring trimPath;
};

// ── Parsing, free of side effects (tests/selftest.cpp) ───

std::wstring FormatSize(uint64_t bytes);
// Type by the magic numbers in the first 68 KB: "luks", "lvm", "ext4", ... or empty
std::wstring fsFromBytes(const unsigned char* b, size_t n);
std::wstring labelFromBytes(const std::wstring& fs, const unsigned char* b, size_t n);
// The same names from `blkid <dev>` output, util-linux or busybox
std::wstring fsFromBlkid(const std::wstring& out);
std::wstring blkidValue(const std::wstring& out, const std::wstring& key);
// "/mnt//data/" -> "/mnt/data", the way the kernel lists it. Empty when it cannot be used.
std::wstring cleanMountPoint(const std::wstring& path);
// "\\?\usbstor#disk&ven_x#123#{guid}" -> "usbstor\disk&ven_x\123"
std::wstring instanceIdFromPath(const std::wstring& path);
// "my--vg-root" -> "my-vg": device mapper doubles the dashes inside names
std::wstring vgFromMapperName(const std::wstring& name);
// Which device appeared after attaching. Empty when it cannot be told for sure.
std::wstring pickDevice(const std::map<std::wstring, uint64_t>& before,
                        const std::map<std::wstring, uint64_t>& after, uint64_t size, bool justAttached);
// One line of the script in syncMounts(): fills v and the disk it sits on
bool parseMountLine(const std::wstring& line, MountedVolume& v, std::wstring& base);

// ── Operations ───────────────────────────────────────────

// connect, disconnect, eject, syncMounts and compact are slow and meant for worker
// threads; they take turns. mounted() may be called from anywhere.
class Operations {
public:
    WSLBridge bridge;

    // Questions asked in the middle of an operation, on the worker thread.
    // askKey fills in the exact key bytes; retry is set after a wrong one.
    std::function<bool(bool retry, std::string& key)> askKey;
    std::function<bool(const std::wstring& text, bool risky)> confirm;

    bool getPhysicalDisks(std::vector<DiskInfo>& disks);  // false: Windows gave no answer

    // All of them return false with an empty msg when the user cancelled.
    bool connect(const DiskInfo& disk, const PartitionInfo& part, const MountOptions& o, std::wstring& msg);
    bool disconnect(const std::wstring& distro, const std::wstring& mountPoint, std::wstring& msg);
    bool disconnectAll(std::wstring& msg);
    bool eject(const DiskInfo& disk, std::wstring& msg);

    // Brings the list in line with what is really mounted; returns how many were new.
    // Fills in the partitions of attached disks, which Windows does not see.
    int syncMounts(std::vector<DiskInfo>& disks);

    std::vector<WSLImage> getWSLImages();
    bool compact(const WSLImage& img, std::wstring& msg);  // shuts down ALL of WSL

    void openInExplorer(const std::wstring& distro, const std::wstring& mountPoint);

    std::vector<MountedVolume> mounted() const;

private:
    std::mutex m_opMtx;             // one operation at a time
    mutable std::mutex m_mtx;       // guards m_mounted
    std::vector<MountedVolume> m_mounted;
    struct Attached { std::wstring device, instanceId; };  // the name in WSL ("sdf"), and whose it is
    std::map<int, Attached> m_attached;  // by disk number, under m_opMtx

    std::map<std::wstring, uint64_t> blockDevices(const std::wstring& distro);
    void findAttached(std::vector<DiskInfo>& disks, const std::wstring& distro);
    std::wstring attachDisk(const DiskInfo& disk, const std::wstring& distro, std::wstring& msg);
    bool releaseDisk(int diskNum, std::wstring& msg);
    std::wstring partitionDevice(const std::wstring& base, uint64_t offset, const std::wstring& distro);
    std::wstring detectType(const std::wstring& device, const std::wstring& distro);
    bool ensureTool(const std::wstring& cmd, const std::wstring& package, const std::wstring& distro, std::wstring& msg);

    // Opens whatever is on the device, layer by layer, and mounts what is at the bottom
    bool mountDevice(const std::wstring& device, const std::wstring& mountPoint, const std::wstring& type,
                     MountedVolume v, std::wstring& msg);
    bool mountLuks(const std::wstring& device, const std::wstring& mountPoint, MountedVolume v, std::wstring& msg);
    bool mountLvm(const std::wstring& device, const std::wstring& mountPoint, MountedVolume v, std::wstring& msg);

    bool disconnectOne(const std::wstring& distro, const std::wstring& mountPoint, std::wstring& msg);
    CommandResult runDiskpart(const std::wstring& script);
};
