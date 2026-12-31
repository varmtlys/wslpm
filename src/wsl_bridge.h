#pragma once
#include <string>
#include <vector>
#include <functional>
#include <mutex>
#include <windows.h>

struct CommandResult {
    int exitCode = -1;
    std::wstring output;
    std::wstring error;
    bool timedOut = false;
    bool success() const { return exitCode == 0; }
};

// Output encoding of a child process
enum class OutEnc {
    UTF8,     // PowerShell (forced), shell scripts inside WSL
    UTF16LE,  // wsl.exe native messages
    OEM       // console tools like diskpart (CP866 on Russian Windows)
};

constexpr int kNoTimeLimit = -1;
constexpr int kTimeLimit = 120000;  // WSL may have to start first

class WSLBridge {
public:
    WSLBridge();

    // streamLog: post each output line to the log window as it arrives
    // (progress of long-running tools; not supported for UTF16LE)
    // When the time is up, the process is stopped together with everything it started.
    CommandResult RunProcess(const std::wstring& commandLine,
                             int timeoutMs = kTimeLimit,
                             const std::string& stdinData = "",
                             OutEnc enc = OutEnc::UTF8,
                             bool streamLog = false);

    void setLogWindow(HWND hw) { m_logHwnd = hw; }
    void note(const std::wstring& msg) { log(msg); } // progress notes from Operations

    // Called with 0..100 when a streamed line ends with a percentage.
    // Set/clear from the same thread that calls RunProcess.
    void setProgressCallback(std::function<void(int)> cb) { m_progressCb = std::move(cb); }

    CommandResult runPowerShell(const std::wstring& script, int timeoutMs = kTimeLimit);

    // Runs a shell script inside the distribution as root: WSL lets the owner of the
    // distribution in without a password, so sudo is not involved. The secret, if any,
    // becomes the script's stdin; it reaches neither the log nor a command line.
    CommandResult runWSL(const std::wstring& script, const std::wstring& distro,
                         int timeoutMs = kTimeLimit, const std::string& secret = "");
    // The same, but not waited for: it outlives this process
    void startDetached(const std::wstring& script, const std::wstring& distro);
    CommandResult runWslExe(const std::wstring& args, int timeoutMs = kTimeLimit);

    // Installed distributions with the default one marked. Docker's own is left out.
    std::vector<std::pair<std::wstring, bool>> getDistros();
    std::vector<std::wstring> getRunningDistros();  // names only, Docker included
    // The output of `wsl --list --verbose`. WSL 1 is left out: it cannot use disks.
    static std::vector<std::pair<std::wstring, bool>> parseDistros(const std::wstring& out);
    // Who Explorer acts as under \\wsl.localhost; empty when that is not known
    std::wstring defaultUid(const std::wstring& distro);
    static bool isDockerDistro(const std::wstring& name);

    static std::string  WideToUTF8(const std::wstring& w);

    // Absolute quoted path to a System32 binary — avoids PATH/CWD hijacking
    static std::wstring SysExe(const std::wstring& relPath);

private:
    // One child process at a time: they inherit handles, and a pipe end leaked into
    // a neighbour would keep the reader waiting for that neighbour to exit.
    std::mutex m_runMtx;

    HWND m_logHwnd = nullptr;
    std::function<void(int)> m_progressCb;
    void log(const std::wstring& msg);
};
