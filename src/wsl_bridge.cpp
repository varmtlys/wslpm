#include "wsl_bridge.h"
#include "resource.h"
#include <thread>
#include <algorithm>
#include <sstream>
#include <wincrypt.h>

// ── Helpers ──────────────────────────────────────────────

std::string WSLBridge::WideToUTF8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr);
    return s;
}

// wsl.exe puts its warnings (about a proxy, for one) next to the output of the command
WSLBridge::WSLBridge() { SetEnvironmentVariableW(L"WSL_DISABLE_WARNINGS", L"1"); }

std::wstring WSLBridge::SysExe(const std::wstring& relPath) {
    wchar_t dir[MAX_PATH];
    UINT n = GetSystemDirectoryW(dir, MAX_PATH);
    return L"\"" + std::wstring(dir, n) + L"\\" + relPath + L"\"";
}

// Decode raw bytes as UTF-16LE (used for wsl.exe native commands)
static std::wstring DecodeUTF16LE(const std::string& bytes) {
    if (bytes.size() < 2) return L"";
    const wchar_t* start = (const wchar_t*)bytes.data();
    size_t len = bytes.size() / 2;
    // Skip BOM if present
    if (len > 0 && start[0] == 0xFEFF) { start++; len--; }
    std::wstring r(start, len);
    // Remove embedded nulls
    r.erase(std::remove(r.begin(), r.end(), L'\0'), r.end());
    return r;
}

// Decode raw bytes with the given codepage (UTF-8 or console OEM)
static std::wstring DecodeMB(const std::string& bytes, UINT codepage) {
    if (bytes.empty()) return L"";
    int n = MultiByteToWideChar(codepage, 0, bytes.c_str(), (int)bytes.size(), nullptr, 0);
    if (n > 0) {
        std::wstring w(n, 0);
        MultiByteToWideChar(codepage, 0, bytes.c_str(), (int)bytes.size(), w.data(), n);
        w.erase(std::remove(w.begin(), w.end(), L'\0'), w.end());
        return w;
    }
    return L"";
}

static std::wstring DecodeBytes(const std::string& bytes, OutEnc enc) {
    switch (enc) {
    case OutEnc::UTF16LE: return DecodeUTF16LE(bytes);
    case OutEnc::OEM:     return DecodeMB(bytes, CP_OEMCP);
    default:              return DecodeMB(bytes, CP_UTF8);
    }
}

static std::wstring Base64Encode(const void* data, size_t size) {
    DWORD len = 0;
    CryptBinaryToStringW((const BYTE*)data, (DWORD)size,
                          CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, nullptr, &len);
    std::wstring out(len, 0);
    CryptBinaryToStringW((const BYTE*)data, (DWORD)size,
                          CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, out.data(), &len);
    out.resize(len);
    while (!out.empty() && (out.back() == L'\r' || out.back() == L'\n' || out.back() == 0))
        out.pop_back();
    return out;
}

// ── RunProcess ───────────────────────────────────────────

CommandResult WSLBridge::RunProcess(const std::wstring& commandLine,
                                    int timeoutMs,
                                    const std::string& stdinData,
                                    OutEnc enc,
                                    bool streamLog) {
    std::lock_guard<std::mutex> runLock(m_runMtx);
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};

    HANDLE hOutR = nullptr, hOutW = nullptr;
    if (!CreatePipe(&hOutR, &hOutW, &sa, 0))
        return {-1, L"", L"CreatePipe failed"};
    SetHandleInformation(hOutR, HANDLE_FLAG_INHERIT, 0);

    HANDLE hInR = nullptr, hInW = nullptr;
    if (!stdinData.empty()) {
        // Room for all of it: writing must not wait for a child that does not read
        if (!CreatePipe(&hInR, &hInW, &sa, (DWORD)stdinData.size())) {
            CloseHandle(hOutR);
            CloseHandle(hOutW);
            return {-1, L"", L"CreatePipe(In) failed"};
        }
        SetHandleInformation(hInW, HANDLE_FLAG_INHERIT, 0);
        SetHandleInformation(hInR, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    }

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.hStdOutput = hOutW;
    si.hStdError  = hOutW;
    si.hStdInput  = hInR ? hInR : INVALID_HANDLE_VALUE;
    si.wShowWindow = SW_HIDE;

    PROCESS_INFORMATION pi{};
    std::wstring cmd = commandLine;
    log(L"> " + cmd);

    BOOL ok = CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, TRUE,
                              CREATE_NO_WINDOW | CREATE_SUSPENDED, nullptr, nullptr, &si, &pi);
    CloseHandle(hOutW);
    if (hInR) CloseHandle(hInR);

    if (!ok) {
        CloseHandle(hOutR);
        if (hInW) CloseHandle(hInW);
        log(L"! CreateProcess failed");
        return {-1, L"", L"CreateProcess failed"};
    }

    // System32\wsl.exe only starts the real one, which holds the output pipe: stopping
    // the first process alone would leave the reader below waiting for the second.
    HANDLE job = CreateJobObjectW(nullptr, nullptr);
    if (job) AssignProcessToJobObject(job, pi.hProcess);
    ResumeThread(pi.hThread);

    // Write stdin
    if (hInW && !stdinData.empty()) {
        DWORD written;
        WriteFile(hInW, stdinData.c_str(), (DWORD)stdinData.size(), &written, nullptr);
        CloseHandle(hInW);
        hInW = nullptr;
    }
    if (hInW) CloseHandle(hInW);

    // Read stdout in thread; optionally stream complete lines to the log as they arrive
    // (line streaming only for byte encodings — UTF-16LE chunks may split a code unit)
    bool stream = streamLog && enc != OutEnc::UTF16LE;
    std::string rawOutput;
    std::thread reader([&]() {
        char buf[4096];
        DWORD bytesRead;
        size_t lineStart = 0;
        std::wstring lastLine; // suppress repeated progress lines
        while (ReadFile(hOutR, buf, sizeof(buf) - 1, &bytesRead, nullptr) && bytesRead > 0) {
            rawOutput.append(buf, bytesRead);
            if (!stream) continue;
            size_t nl;
            while ((nl = rawOutput.find_first_of("\r\n", lineStart)) != std::string::npos) {
                std::string lineA = rawOutput.substr(lineStart, nl - lineStart);
                lineStart = nl + 1;
                if (!lineA.empty()) {
                    std::wstring lineW = DecodeBytes(lineA, enc);
                    if (!lineW.empty() && lineW != lastLine) {
                        log(lineW);
                        lastLine = lineW;
                        // diskpart progress lines look like "...:  NN" in any locale —
                        // take the number only when nothing but digits follows the last ':'
                        if (m_progressCb) {
                            size_t colon = lineW.rfind(L':');
                            if (colon != std::wstring::npos) {
                                int val = 0;
                                bool digits = false, clean = true;
                                for (size_t i = colon + 1; i < lineW.size(); i++) {
                                    wchar_t c = lineW[i];
                                    if (c >= L'0' && c <= L'9') { val = val * 10 + (c - L'0'); digits = true; }
                                    else if (c != L' ' && c != L'\t') { clean = false; break; }
                                }
                                if (digits && clean && val <= 100) m_progressCb(val);
                            } else if (lineW.find(L"percent") != std::wstring::npos) {
                                // English diskpart: "  NN percent completed"
                                int val = 0; bool digits = false;
                                for (wchar_t c : lineW) {
                                    if (c >= L'0' && c <= L'9') { val = val * 10 + (c - L'0'); digits = true; }
                                    else if (digits) break;
                                    else if (c != L' ' && c != L'\t') break;
                                }
                                if (digits && val <= 100) m_progressCb(val);
                            }
                        }
                    }
                }
            }
        }
    });

    const bool timedOut = WaitForSingleObject(pi.hProcess, (DWORD)timeoutMs) == WAIT_TIMEOUT;
    if (timedOut) {
        if (job) TerminateJobObject(job, (UINT)-1);
        TerminateProcess(pi.hProcess, (UINT)-1);
        log(L"! Process timed out");
    }

    reader.join();
    CloseHandle(hOutR);
    if (job) CloseHandle(job);

    DWORD exitCode = (DWORD)-1;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    std::wstring decoded = DecodeBytes(rawOutput, enc);
    if (!decoded.empty() && !stream) log(L"OUT: " + decoded); // streamed output was already logged
    log(L"# Exit code: " + std::to_wstring(exitCode));
    return {(int)exitCode, decoded, L"", timedOut};
}

void WSLBridge::log(const std::wstring& msg) {
    if (m_logHwnd) {
        std::wstring* p = new std::wstring(msg + L"\r\n");
        PostMessageW(m_logHwnd, WM_APP_COMMAND_LOG, 0, (LPARAM)p);
    }
}

// ── PowerShell ───────────────────────────────────────────

CommandResult WSLBridge::runPowerShell(const std::wstring& script, int timeoutMs) {
    // Force UTF-8 output; silence progress records (they go to stderr as CLIXML noise).
    // Modules only from the system: those in the user's Documents would run elevated.
    std::wstring fullScript =
        L"$env:PSModulePath = \"$PSHOME\\Modules\"; "
        L"$ProgressPreference = 'SilentlyContinue'; "
        L"[Console]::OutputEncoding = [System.Text.Encoding]::UTF8; " + script;
    std::wstring b64 = Base64Encode(fullScript.c_str(), fullScript.size() * sizeof(wchar_t));
    std::wstring cmd = SysExe(L"WindowsPowerShell\\v1.0\\powershell.exe") +
                       L" -NoProfile -NonInteractive -EncodedCommand " + b64;
    return RunProcess(cmd, timeoutMs, "", OutEnc::UTF8);
}

// ── WSL ──────────────────────────────────────────────────

static std::wstring rootShell(const std::wstring& distro) {
    return WSLBridge::SysExe(L"wsl.exe") + L" -d \"" + distro + L"\" -u root -- sh";
}

CommandResult WSLBridge::runWSL(const std::wstring& script, const std::wstring& distro,
                                int timeoutMs, const std::string& secret) {
    log(L"# " + script);
    // The braces make sh read the whole script before it runs anything, so a command
    // that reads its stdin cannot swallow the rest of it.
    std::string body = WideToUTF8(L"{\n" + script + L"\n} </dev/null\n");
    if (!secret.empty()) {
        std::wstring encoded = Base64Encode(secret.data(), secret.size());
        std::string bytes = WideToUTF8(encoded);
        const std::string rest = WideToUTF8(L"' | base64 -d | {\n" + script + L"\n}\n");
        body.reserve(16 + bytes.size() + rest.size());  // growing would leave copies of the secret behind
        body = "printf %s '";
        body.append(bytes).append(rest);
        SecureZeroMemory(encoded.data(), encoded.size() * sizeof(wchar_t));
        SecureZeroMemory(bytes.data(), bytes.size());
    }
    auto result = RunProcess(rootShell(distro), timeoutMs, body, OutEnc::UTF8);
    SecureZeroMemory(body.data(), body.size());
    return result;
}

void WSLBridge::startDetached(const std::wstring& script, const std::wstring& distro) {
    std::lock_guard<std::mutex> runLock(m_runMtx);
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE inR = nullptr, inW = nullptr;
    if (!CreatePipe(&inR, &inW, &sa, 0)) return;
    SetHandleInformation(inW, HANDLE_FLAG_INHERIT, 0);
    HANDLE nul = CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                             OPEN_EXISTING, 0, nullptr);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = inR;
    si.hStdOutput = si.hStdError = nul;
    PROCESS_INFORMATION pi{};
    std::wstring cmd = rootShell(distro);
    if (CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        const std::string body = WideToUTF8(script + L"\n");
        DWORD written;
        WriteFile(inW, body.data(), (DWORD)body.size(), &written, nullptr);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    CloseHandle(inR);
    CloseHandle(inW);
    CloseHandle(nul);
}

CommandResult WSLBridge::runWslExe(const std::wstring& args, int timeoutMs) {
    return RunProcess(SysExe(L"wsl.exe") + L" " + args, timeoutMs, "", OutEnc::UTF16LE);
}

std::vector<std::pair<std::wstring, bool>> WSLBridge::parseDistros(const std::wstring& out) {
    // [*] NAME   STATE   VERSION, with a header that names the columns the same way
    std::vector<std::pair<std::wstring, bool>> distros;
    std::wistringstream ss(out);
    std::wstring line;
    while (std::getline(ss, line)) {
        const bool isDefault = line.rfind(L"*", 0) == 0;
        std::wistringstream cols(line.substr(isDefault));
        std::wstring name, word, version;
        cols >> name;
        while (cols >> word) version = word;
        if (version == L"2") distros.push_back({name, isDefault});
    }
    return distros;
}

std::vector<std::wstring> WSLBridge::getRunningDistros() {
    std::vector<std::wstring> names;  // the command fails when nothing is running
    for (auto& d : parseDistros(runWslExe(L"--list --running --verbose").output)) names.push_back(d.first);
    return names;
}

bool WSLBridge::isDockerDistro(const std::wstring& name) {
    return name.rfind(L"docker-desktop", 0) == 0;
}

std::vector<std::pair<std::wstring, bool>> WSLBridge::getDistros() {
    auto distros = parseDistros(runWslExe(L"--list --verbose").output);
    distros.erase(std::remove_if(distros.begin(), distros.end(), [](auto& d) { return isDockerDistro(d.first); }), distros.end());
    return distros;
}

std::wstring WSLBridge::defaultUid(const std::wstring& distro) {
    const std::wstring out = RunProcess(SysExe(L"wsl.exe") + L" -d \"" + distro + L"\" --exec id -u").output;
    const std::wstring uid = out.substr(0, out.find_first_not_of(L"0123456789"));
    return uid;
}
