#pragma once
#include <windows.h>

#include <string>

#include "i18n.h"
#include "theme.h"

// User choices, in HKCU\Software\wslpm. Language and theme are handled here, the
// window reads and writes "Distro" and "OpenAfter" itself.
namespace Prefs {

    inline std::wstring read(const wchar_t* name, const wchar_t* fallback) {
        wchar_t buf[256];
        DWORD size = sizeof(buf);
        if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\wslpm", name, RRF_RT_REG_SZ, nullptr, buf, &size)
            == ERROR_SUCCESS)
            return buf;
        return fallback;
    }

    inline void write(const wchar_t* name, const std::wstring& value) {
        HKEY key;
        if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\wslpm", 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key,
                            nullptr) != ERROR_SUCCESS)
            return;
        RegSetValueExW(key, name, 0, REG_SZ, (const BYTE*)value.c_str(),
                       (DWORD)((value.size() + 1) * sizeof(wchar_t)));
        RegCloseKey(key);
    }

    inline void load() {
        setLanguage(read(L"Language", L"auto"));
        Theme::setMode(read(L"Theme", L"system"));
    }

    inline void save() {
        write(L"Language", language());
        write(L"Theme", Theme::mode());
    }
}
