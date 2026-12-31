#include "i18n.h"

#include <windows.h>

#include <cstdarg>
#include <vector>

namespace {

#include "lang/ar.h"
#include "lang/cs.h"
#include "lang/de.h"
#include "lang/en.h"
#include "lang/es.h"
#include "lang/fr.h"
#include "lang/hi.h"
#include "lang/id.h"
#include "lang/it.h"
#include "lang/ja.h"
#include "lang/ko.h"
#include "lang/nl.h"
#include "lang/pl.h"
#include "lang/pt.h"
#include "lang/ru.h"
#include "lang/sv.h"
#include "lang/tr.h"
#include "lang/uk.h"
#include "lang/vi.h"
#include "lang/zh.h"

// Refuses to compile when a language has a string too few or too many
template <size_t N>
constexpr const wchar_t* const* complete(const wchar_t* const (&text)[N]) {
    static_assert(N == S_COUNT, "a translation is missing or superfluous");
    return text;
}

struct Language {
    const wchar_t* code;
    const wchar_t* name;            // in the language itself
    WORD windowsId;                 // primary language id, for "auto"
    const wchar_t* const* text;
};

const Language kLanguages[] = {
    { L"en", L"English", LANG_ENGLISH, complete(kEn) },
    { L"id", L"Bahasa Indonesia", LANG_INDONESIAN, complete(kId) },
    { L"cs", L"Čeština", LANG_CZECH, complete(kCs) },
    { L"de", L"Deutsch", LANG_GERMAN, complete(kDe) },
    { L"es", L"Español", LANG_SPANISH, complete(kEs) },
    { L"fr", L"Français", LANG_FRENCH, complete(kFr) },
    { L"it", L"Italiano", LANG_ITALIAN, complete(kIt) },
    { L"nl", L"Nederlands", LANG_DUTCH, complete(kNl) },
    { L"pl", L"Polski", LANG_POLISH, complete(kPl) },
    { L"pt", L"Português", LANG_PORTUGUESE, complete(kPt) },
    { L"sv", L"Svenska", LANG_SWEDISH, complete(kSv) },
    { L"vi", L"Tiếng Việt", LANG_VIETNAMESE, complete(kVi) },
    { L"tr", L"Türkçe", LANG_TURKISH, complete(kTr) },
    { L"ru", L"Русский", LANG_RUSSIAN, complete(kRu) },
    { L"uk", L"Українська", LANG_UKRAINIAN, complete(kUk) },
    { L"ar", L"العربية", LANG_ARABIC, complete(kAr) },
    { L"hi", L"हिन्दी", LANG_HINDI, complete(kHi) },
    { L"zh", L"中文", LANG_CHINESE, complete(kZh) },
    { L"ja", L"日本語", LANG_JAPANESE, complete(kJa) },
    { L"ko", L"한국어", LANG_KOREAN, complete(kKo) },
};

const Language* g_lang = &kLanguages[0];
std::wstring g_code = L"auto";

}  // namespace

void setLanguage(const std::wstring& code) {
    g_code = L"auto";
    g_lang = &kLanguages[0];
    const WORD system = PRIMARYLANGID(GetUserDefaultUILanguage());
    for (auto& l : kLanguages) {
        if (code == l.code) {
            g_lang = &l;
            g_code = code;
            return;
        }
        if (l.windowsId == system) g_lang = &l;
    }
}

const std::wstring& language() { return g_code; }

const wchar_t* tr(Str id) { return id >= 0 && id < S_COUNT ? g_lang->text[id] : L""; }

bool rtl() {
    DWORD layout = 0;
    GetLocaleInfoEx(g_lang->code, LOCALE_IREADINGLAYOUT | LOCALE_RETURN_NUMBER, (LPWSTR)&layout, sizeof(layout) / sizeof(wchar_t));
    return layout == 1;
}

std::wstring ltr(const std::wstring& s) { return rtl() ? L"\u200E" + s + L"\u200E" : s; }

const wchar_t* languageCode(size_t index) {
    if (index == 0) return L"auto";
    return index <= std::size(kLanguages) ? kLanguages[index - 1].code : nullptr;
}

const wchar_t* languageName(size_t index) {
    if (index == 0) return L"Auto";
    return index <= std::size(kLanguages) ? kLanguages[index - 1].name : L"";
}

std::wstring trf(Str id, ...) {
    std::wstring fmt = tr(id);
    if (rtl())
        for (size_t at = 0; (at = fmt.find(L"%s", at)) != std::wstring::npos; at += 4) fmt.replace(at, 2, ltr(L"%s"));
    va_list ap;
    va_start(ap, id);
    const int n = _vscwprintf(fmt.c_str(), ap);
    va_end(ap);
    if (n < 0) return fmt;
    std::vector<wchar_t> buf((size_t)n + 1);
    va_start(ap, id);
    vswprintf_s(buf.data(), buf.size(), fmt.c_str(), ap);
    va_end(ap);
    return buf.data();
}
