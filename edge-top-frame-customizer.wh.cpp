
// ==WindhawkMod==
// @id              edge-top-frame-customizer
// @name            Edge Top Frame Customizer
// @name:ko-KR      Edge 상단 프레임 사용자 지정
// @description     Customize Workspaces labels, pinned tab width, drag areas and Touch mode on the verified Edge 158 x64 build.
// @description:ko-KR 검증된 Edge 158 x64에서 Workspace 라벨, 가로 고정 탭 너비, 최소 드래그 영역 너비와 터치 모드를 조정합니다.
// @version         0.2.7
// @include         msedge.exe
// @architecture    x86-64
// @compilerOptions -lbcrypt -lshell32 -lcomctl32 -licu
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
On the verified x64 Edge 158.0.4370.45 build, Touch mode changes the tab row
and toolbar together through Edge's native browser preference.
Restart Edge after changing pinned tab width or minimum drag area width.
Choose 72 DIP for native pinned tabs and 42 DIP for the native drag area.
Choose 0, 1 or 2 Workspaces name characters after the emoji, then restart Edge.
Use Edge's label to restore the native display after restarting.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- pinnedTabWidth: "72"
  $name: Pinned tab width (DIP)
  $name:ko-KR: 고정 탭 너비 (DIP)
  $description: Select a width from 32 to 72 DIP. Restart Edge after saving.
  $description:ko-KR: 32~72 DIP 중 선택합니다. 저장한 너비는 Edge를 다시 시작하면 적용됩니다.
  $options:
  - "32": "32 DIP"
  - "33": "33 DIP"
  - "34": "34 DIP"
  - "35": "35 DIP"
  - "36": "36 DIP"
  - "37": "37 DIP"
  - "38": "38 DIP"
  - "39": "39 DIP"
  - "40": "40 DIP"
  - "41": "41 DIP"
  - "42": "42 DIP"
  - "43": "43 DIP"
  - "44": "44 DIP"
  - "45": "45 DIP"
  - "46": "46 DIP"
  - "47": "47 DIP"
  - "48": "48 DIP"
  - "49": "49 DIP"
  - "50": "50 DIP"
  - "51": "51 DIP"
  - "52": "52 DIP"
  - "53": "53 DIP"
  - "54": "54 DIP"
  - "55": "55 DIP"
  - "56": "56 DIP"
  - "57": "57 DIP"
  - "58": "58 DIP"
  - "59": "59 DIP"
  - "60": "60 DIP"
  - "61": "61 DIP"
  - "62": "62 DIP"
  - "63": "63 DIP"
  - "64": "64 DIP"
  - "65": "65 DIP"
  - "66": "66 DIP"
  - "67": "67 DIP"
  - "68": "68 DIP"
  - "69": "69 DIP"
  - "70": "70 DIP"
  - "71": "71 DIP"
  - "72": "72 DIP"
- minimumDragAreaWidth: "42"
  $name: Minimum drag area width (DIP)
  $name:ko-KR: 최소 드래그 영역 너비 (DIP)
  $description: "Choose 10–100 DIP and restart Edge. The default (42) restores the native grip: 42 DIP with Touch mode off, 44 DIP with it on."
  $description:ko-KR: "10~100 DIP 중 선택한 뒤 Edge를 다시 시작하세요. 기본값(42)은 Edge 기본 너비를 복원합니다. 터치 모드를 끄면 42 DIP, 켜면 44 DIP입니다."
  $options:
  - "10": "10 DIP"
  - "11": "11 DIP"
  - "12": "12 DIP"
  - "13": "13 DIP"
  - "14": "14 DIP"
  - "15": "15 DIP"
  - "16": "16 DIP"
  - "17": "17 DIP"
  - "18": "18 DIP"
  - "19": "19 DIP"
  - "20": "20 DIP"
  - "21": "21 DIP"
  - "22": "22 DIP"
  - "23": "23 DIP"
  - "24": "24 DIP"
  - "25": "25 DIP"
  - "26": "26 DIP"
  - "27": "27 DIP"
  - "28": "28 DIP"
  - "29": "29 DIP"
  - "30": "30 DIP"
  - "31": "31 DIP"
  - "32": "32 DIP"
  - "33": "33 DIP"
  - "34": "34 DIP"
  - "35": "35 DIP"
  - "36": "36 DIP"
  - "37": "37 DIP"
  - "38": "38 DIP"
  - "39": "39 DIP"
  - "40": "40 DIP"
  - "41": "41 DIP"
  - "42": "42 DIP"
  - "43": "43 DIP"
  - "44": "44 DIP"
  - "45": "45 DIP"
  - "46": "46 DIP"
  - "47": "47 DIP"
  - "48": "48 DIP"
  - "49": "49 DIP"
  - "50": "50 DIP"
  - "51": "51 DIP"
  - "52": "52 DIP"
  - "53": "53 DIP"
  - "54": "54 DIP"
  - "55": "55 DIP"
  - "56": "56 DIP"
  - "57": "57 DIP"
  - "58": "58 DIP"
  - "59": "59 DIP"
  - "60": "60 DIP"
  - "61": "61 DIP"
  - "62": "62 DIP"
  - "63": "63 DIP"
  - "64": "64 DIP"
  - "65": "65 DIP"
  - "66": "66 DIP"
  - "67": "67 DIP"
  - "68": "68 DIP"
  - "69": "69 DIP"
  - "70": "70 DIP"
  - "71": "71 DIP"
  - "72": "72 DIP"
  - "73": "73 DIP"
  - "74": "74 DIP"
  - "75": "75 DIP"
  - "76": "76 DIP"
  - "77": "77 DIP"
  - "78": "78 DIP"
  - "79": "79 DIP"
  - "80": "80 DIP"
  - "81": "81 DIP"
  - "82": "82 DIP"
  - "83": "83 DIP"
  - "84": "84 DIP"
  - "85": "85 DIP"
  - "86": "86 DIP"
  - "87": "87 DIP"
  - "88": "88 DIP"
  - "89": "89 DIP"
  - "90": "90 DIP"
  - "91": "91 DIP"
  - "92": "92 DIP"
  - "93": "93 DIP"
  - "94": "94 DIP"
  - "95": "95 DIP"
  - "96": "96 DIP"
  - "97": "97 DIP"
  - "98": "98 DIP"
  - "99": "99 DIP"
  - "100": "100 DIP"
- touchMode: "edge"
  $name: Edge Touch mode
  $name:ko-KR: Edge 터치 모드
  $description: Save On or Off to update Edge immediately. Each choice shows the measured tab row and address toolbar heights.
  $description:ko-KR: 켜기 또는 끄기를 저장하면 Edge에 바로 적용됩니다. 각 항목에 실측한 탭 행과 주소 도구 모음 높이가 표시됩니다.
  $options:
  - edge: "Use Edge's setting"
  - "on": "On (tab row 47 DIP, toolbar 52 DIP)"
  - "off": "Off (tab row 41 DIP, toolbar 40 DIP)"
  $options:ko-KR:
  - edge: "Edge 설정 따르기"
  - "on": "켜기 (탭 행 47 DIP, 도구 모음 52 DIP)"
  - "off": "끄기 (탭 행 41 DIP, 도구 모음 40 DIP)"
- workspaceNameCharacters: "edge"
  $name: Workspaces name characters
  $name:ko-KR: Workspace 이름 표시 글자 수
  $description: Show the emoji and up to this many name characters. Save and restart Edge.
  $description:ko-KR: 이모지 뒤에 표시할 이름의 글자 수를 선택한 뒤 Edge를 다시 시작하세요.
  $options:
  - edge: "Use Edge's label"
  - "0": "Emoji only"
  - "1": "Emoji and 1 character"
  - "2": "Emoji and 2 characters"
  $options:ko-KR:
  - edge: "Edge 기본 표시"
  - "0": "이모지만"
  - "1": "이모지와 한 글자"
  - "2": "이모지와 두 글자"
*/
// ==/WindhawkModSettings==

#include <cstdint>
#include <limits>
#include <memory>
#include <new>
#include <optional>
#include <string>
#include <string_view>

// Windows exports this ICU subset from icu.dll. Declare the C ABI here so the
// mod builds with Windhawk's bundled compiler without a Windows SDK include path.
extern "C" {
struct UBreakIterator;
__declspec(dllimport) UBreakIterator* __cdecl ubrk_open(
    int32_t type, const char* locale, const char16_t* text, int32_t length, int32_t* status);
__declspec(dllimport) int32_t __cdecl ubrk_next(UBreakIterator* iterator);
__declspec(dllimport) void __cdecl ubrk_close(UBreakIterator* iterator);
__declspec(dllimport) int8_t __cdecl u_hasBinaryProperty(int32_t codePoint, int32_t property);
}

namespace {
constexpr int32_t kIcuCharacterBreak = 0;
constexpr int32_t kIcuDone = -1;
constexpr int32_t kIcuRegionalIndicator = 62;
constexpr int32_t kIcuExtendedPictographic = 64;
constexpr int kNativeWorkspaceName = -1;

std::optional<std::u16string> FormatWorkspaceButtonLabel(
    std::u16string_view emoji, std::u16string_view name, uint32_t limit) {
    std::u16string label(emoji);
    if (limit == 0 || name.empty()) return label;

    size_t end = name.size();
    if (limit < end) {
        if (end > static_cast<size_t>((std::numeric_limits<int32_t>::max)()))
            return std::nullopt;
        int32_t status = 0;
        std::unique_ptr<UBreakIterator, decltype(&ubrk_close)> characters(
            ubrk_open(kIcuCharacterBreak, "", name.data(), static_cast<int32_t>(end), &status),
            &ubrk_close);
        // ICU warning values are negative and preserve a usable iterator.
        if (!characters || status > 0) return std::nullopt;
        for (uint32_t count = 0; count < limit; ++count) {
            const int32_t boundary = ubrk_next(characters.get());
            if (boundary == kIcuDone) break;
            end = static_cast<size_t>(boundary);
        }
    }
    if (!label.empty()) label.push_back(u' ');
    label.append(name.substr(0, end));
    return label;
}

bool StartsWithWorkspaceEmoji(std::u16string_view emoji) {
    if (emoji.empty()) return false;
    int32_t first = emoji.front();
    if (emoji.size() > 1 && first >= 0xd800 && first <= 0xdbff &&
        emoji[1] >= 0xdc00 && emoji[1] <= 0xdfff) {
        first = 0x10000 + ((first - 0xd800) << 10) + (emoji[1] - 0xdc00);
    }
    return u_hasBinaryProperty(first, kIcuExtendedPictographic) ||
           u_hasBinaryProperty(first, kIcuRegionalIndicator) || emoji.back() == u'\u20e3';
}

int WorkspaceNameLimit(std::wstring_view value) {
    if (value.size() != 1 || value.front() < L'0' || value.front() > L'2')
        return kNativeWorkspaceName;
    return value.front() - L'0';
}
}  // namespace

#ifndef WORKSPACE_LABEL_FORMATTER_TEST
#include <windhawk_api.h>
#include <bcrypt.h>
#include <shellapi.h>
#include <cstring>

#include <windhawk_utils.h>

namespace {
enum class TouchMode { Follow = 0, On = 1, Off = 2 };
TouchMode touchMode;
HANDLE touchStop, touchThread;

TouchMode ReadTouchMode() {
    PCWSTR saved = Wh_GetStringSetting(L"touchMode");
    TouchMode mode = TouchMode::Follow;
    if (saved && wcscmp(saved, L"on") == 0) mode = TouchMode::On;
    if (saved && wcscmp(saved, L"off") == 0) mode = TouchMode::Off;
    if (saved) Wh_FreeStringSetting(saved);
    return mode;
}

using Byte = unsigned char;
struct TabSizes {
    int pinned, minimumActive, minimumInactive, standard;
};
static_assert(sizeof(TabSizes) == 16 && sizeof(void*) == 8);
using GetSizes = TabSizes* (*)(const Byte*, TabSizes*);
using GetMode = int (*)(const void*);
GetSizes originalSizes;
const void* tabVtable;
constexpr int kMinimumWidth = 32;
constexpr int kOriginalWidth = 72;
int requestedWidth;
constexpr int kDefaultDragAreaWidth = 42;
constexpr int kNativeTouchDragAreaWidth = 44;
int minimumDragAreaWidth;
struct HandleSize {
    int width, height;
};
using GetHandleSize = HandleSize* (*)(const void*, HandleSize*, const void*);
GetHandleSize originalHandleSize;
const void* grabHandleVtable;
HANDLE stopEvent;
HANDLE setupThread;

// SHA-256 of the whole on-disk image and the complete size getter, respectively.
// The getter is identified among x64 unwind records, independently of its RVA.
constexpr Byte imageHash[] = {0x30, 0x44, 0xa7, 0x8c, 0x10, 0x82, 0xa8, 0x48, 0x42, 0xad, 0xc9, 0xce, 0x5e, 0x69, 0x76, 0x65, 0x3b, 0x78, 0xde, 0x79, 0xfe, 0xae, 0x08, 0x29, 0x3c, 0xf9, 0xa2, 0xb8, 0x00, 0xb3, 0x69, 0x34};
constexpr Byte getterHash[] = {0x4d, 0x1f, 0xf0, 0xa0, 0xab, 0x3e, 0xe5, 0x22, 0x14, 0xe9, 0xea, 0x89, 0xf2, 0x92, 0xde, 0xca, 0x74, 0xad, 0x86, 0x77, 0x11, 0x1f, 0x7d, 0x1b, 0x38, 0x66, 0x3f, 0xd4, 0xf1, 0x24, 0xaf, 0xa9};

bool MatchesHash(const void* bytes, ULONG length, const Byte (&expected)[32]) {
    Byte digest[32];
    return BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0,
                      (PUCHAR)bytes, length, digest, sizeof(digest)) == 0 &&
           memcmp(digest, expected, sizeof(digest)) == 0;
}

bool VerifiedFile(HMODULE module) {
    wchar_t path[32768];
    DWORD length = GetModuleFileNameW(module, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) return false;
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size;
    bool matches = false;
    if (GetFileSizeEx(file, &size) && size.QuadPart == 385818440) {
        HANDLE mapping = CreateFileMappingW(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
        if (mapping) {
            const void* bytes = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0);
            if (bytes) {
                matches = MatchesHash(bytes, size.LowPart, imageHash);
                UnmapViewOfFile(bytes);
            }
            CloseHandle(mapping);
        }
    }
    CloseHandle(file);
    return matches;
}

template<typename T> T Field(const void* object, size_t offset) {
    T result;
    memcpy(&result, static_cast<const Byte*>(object) + offset, sizeof(result));
    return result;
}

// This entry point is the verified SpaceworkButton override of the Views size
// routine. Its base implementation measures the existing child label.
constexpr size_t kWorkspaceButtonVtable = 0x1258a9e8;
constexpr size_t kCalculatePreferredSizeSlot = 0x2b0;
constexpr size_t kWorkspacePreferredSize = 0x313c520;
constexpr size_t kWorkspaceChildLabel = 0x568;
constexpr size_t kLabelTextGetter = 0xff2f1e;
constexpr size_t kLabelSetTextSlot = 0x3a0;

struct WorkspaceLabelText {
    const char16_t* data;
    size_t length;
};
static_assert(sizeof(WorkspaceLabelText) == 16);
using GetLabelText = WorkspaceLabelText* (*)(const void*, WorkspaceLabelText*);
using SetLabelText = void (*)(void*, const WorkspaceLabelText*);

int workspaceNameCharacters = kNativeWorkspaceName;
const Byte* workspaceButtonVtable;
uintptr_t workspaceCodeStart, workspaceCodeEnd;
GetLabelText getWorkspaceLabelText;
GetHandleSize originalWorkspacePreferredSize;

int ReadWorkspaceNameLimit() {
    PCWSTR saved = Wh_GetStringSetting(L"workspaceNameCharacters");
    const int limit = saved ? WorkspaceNameLimit(saved) : kNativeWorkspaceName;
    if (saved) Wh_FreeStringSetting(saved);
    return limit;
}

void ApplyWorkspaceNameLimit(const void* button) {
    if (Field<const Byte*>(button, 0) != workspaceButtonVtable) return;
    void* label = Field<void*>(button, kWorkspaceChildLabel);
    if (!label) return;
    const auto* vtable = Field<const Byte*>(label, 0);
    const auto setter = Field<uintptr_t>(vtable, kLabelSetTextSlot);
    if (setter < workspaceCodeStart || setter >= workspaceCodeEnd) return;

    WorkspaceLabelText text{};
    if (getWorkspaceLabelText(label, &text) != &text || !text.data ||
        text.length < 3 || text.length > 4096) return;
    const std::u16string_view full(text.data, text.length);
    const size_t separator = full.find(u' ');
    if (separator == full.npos || separator + 1 == full.size()) return;
    const auto emoji = full.substr(0, separator);
    if (!StartsWithWorkspaceEmoji(emoji)) return;

    const auto display = FormatWorkspaceButtonLabel(
        emoji, full.substr(separator + 1), workspaceNameCharacters);
    if (!display || *display == full) return;

    // The parent button retains the full tooltip and accessible name.
    const WorkspaceLabelText replacement{display->data(), display->size()};
    reinterpret_cast<SetLabelText>(setter)(label, &replacement);
}

HandleSize* ReadWorkspacePreferredSize(const void* button, HandleSize* size,
                                       const void* available) {
    // Changing the label can invalidate the parent's preferred size.
    static thread_local bool updating = false;
    if (!updating) {
        updating = true;
        try {
            ApplyWorkspaceNameLimit(button);
        } catch (const std::bad_alloc&) {
            // Leave the native label in place if the prefix cannot be allocated.
        }
        updating = false;
    }
    return originalWorkspacePreferredSize(button, size, available);
}

bool InstallWorkspaceHook(const Byte* base, const IMAGE_NT_HEADERS64* nt) {
    const auto* sections = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
        if (memcmp(sections[i].Name, ".text\0\0\0", 8) != 0) continue;
        workspaceCodeStart = reinterpret_cast<uintptr_t>(base) + sections[i].VirtualAddress;
        workspaceCodeEnd = workspaceCodeStart + sections[i].Misc.VirtualSize;
        break;
    }
    if (!workspaceCodeStart) return false;

    workspaceButtonVtable = base + kWorkspaceButtonVtable;
    const auto* preferredSize = base + kWorkspacePreferredSize;
    if (Field<const Byte*>(workspaceButtonVtable, kCalculatePreferredSizeSlot) != preferredSize)
        return false;

    getWorkspaceLabelText = reinterpret_cast<GetLabelText>(const_cast<Byte*>(base) + kLabelTextGetter);
    return Wh_SetFunctionHook(const_cast<Byte*>(preferredSize),
                              reinterpret_cast<void*>(ReadWorkspacePreferredSize),
                              reinterpret_cast<void**>(&originalWorkspacePreferredSize));
}

// Edge 158's own Touch mode settings handler obtains the browser's Local State
// PrefService and calls SetInteger with a two-word string_view. The preference
// observer uses GetInteger on the same key and relays the change to the layout.
struct PreferenceName {
    const char* data;
    size_t size;
};
static_assert(sizeof(PreferenceName) == 16);

struct TouchRequest {
    Byte* image;
    TouchMode mode;
    UINT message;
};

LRESULT CALLBACK SetTouchPreference(HWND window, UINT message, WPARAM wParam,
                                    LPARAM lParam, DWORD_PTR refData) {
    const auto* request = reinterpret_cast<const TouchRequest*>(refData);
    if (message != request->message || wParam != refData)
        return DefSubclassProc(window, message, wParam, lParam);

    const void* browser = Field<const void*>(request->image, 0x15a52f00);
    if (!browser) return FALSE;
    using GetLocalState = void* (*)(const void*);
    auto localState = Field<GetLocalState>(Field<const void*>(browser, 0), 0x40);
    void* prefs = localState(browser);
    if (!prefs) return FALSE;

    constexpr char key[] = "browser.touch_mode";
    const PreferenceName name{key, sizeof(key) - 1};
    using GetInteger = int (*)(const void*, const PreferenceName*);
    using SetInteger = void (*)(void*, const PreferenceName*, int);
    auto get = reinterpret_cast<GetInteger>(request->image + 0xfe4dfa);
    auto set = reinterpret_cast<SetInteger>(request->image + 0x26364ba);
    const int desired = static_cast<int>(request->mode);
    if (get(prefs, &name) != desired) set(prefs, &name, desired);
    return get(prefs, &name) == desired;
}

BOOL CALLBACK FindBrowserWindow(HWND window, LPARAM result) {
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    wchar_t name[64];
    if (process != GetCurrentProcessId() || !IsWindowVisible(window) ||
        !GetClassNameW(window, name, ARRAYSIZE(name)) || wcscmp(name, L"Chrome_WidgetWin_1") != 0 ||
        !GetWindowTextLengthW(window)) return TRUE;
    *reinterpret_cast<HWND*>(result) = window;
    return FALSE;
}

DWORD WINAPI ApplyTouchModeThread(void*) {
    HWND window = nullptr;
    while (!window && WaitForSingleObject(touchStop, 250) == WAIT_TIMEOUT)
        EnumWindows(FindBrowserWindow, reinterpret_cast<LPARAM>(&window));
    if (!window) return 0;
    HMODULE module = GetModuleHandleW(L"msedge.dll");
    if (!module || !VerifiedFile(module)) return 0;
    auto* image = reinterpret_cast<Byte*>(module);
    // Hash the settings handler's Local State lookup, key construction and
    // SetInteger call, plus the complete GetInteger and SetInteger functions.
    constexpr Byte callHash[] = {0x3f, 0xb7, 0x56, 0xce, 0x74, 0xf9, 0xfc, 0xa8, 0x8b, 0xe6, 0x3a, 0xce, 0x96, 0xee, 0x4f, 0x5b, 0x79, 0x8b, 0x07, 0x52, 0x03, 0x77, 0xdb, 0x63, 0x94, 0x3c, 0x9a, 0x08, 0xdf, 0xca, 0xc4, 0x83};
    constexpr Byte getHash[] = {0x9e, 0xea, 0x39, 0x73, 0x50, 0x38, 0x22, 0x94, 0x1f, 0xa5, 0x9c, 0xb1, 0xef, 0xb6, 0x9a, 0x1d, 0xee, 0x3d, 0x1a, 0x91, 0xb0, 0x0f, 0x45, 0xd6, 0xd4, 0x2d, 0xad, 0xf8, 0x47, 0x19, 0xe7, 0x0f};
    constexpr Byte setHash[] = {0x58, 0x00, 0xc5, 0x29, 0x07, 0xd4, 0x0a, 0x8c, 0x0d, 0x4a, 0x92, 0x00, 0xaa, 0x0e, 0xe8, 0xb7, 0xa8, 0x8d, 0x4f, 0x5f, 0x39, 0xf8, 0xfd, 0x41, 0x11, 0xa6, 0x75, 0x5c, 0xb5, 0xd9, 0x85, 0x26};
    if (!MatchesHash(image + 0x8256eb6, 62, callHash) ||
        !MatchesHash(image + 0xfe4dfa, 71, getHash) ||
        !MatchesHash(image + 0x26364ba, 98, setHash)) {
        Wh_Log(L"Native Edge Touch mode preference unavailable.");
        return 0;
    }

    // PrefService runs on the browser UI thread. The private message dispatches
    // the setter there without navigating a tab or interacting with controls.
    TouchRequest request{image, touchMode, RegisterWindowMessageW(L"EdgeTopFrameCustomizer.TouchMode")};
    if (!request.message || WaitForSingleObject(touchStop, 0) != WAIT_TIMEOUT) return 0;
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(window, SetTouchPreference,
                                                      reinterpret_cast<DWORD_PTR>(&request))) return 0;
    const LRESULT applied = SendMessageW(window, request.message, reinterpret_cast<WPARAM>(&request), 0);
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, SetTouchPreference);
    if (!applied) Wh_Log(L"Edge Touch mode preference could not be confirmed.");
    return 0;
}

void StartTouchWorker() {
    if (touchMode == TouchMode::Follow) return;
    touchStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (touchStop) touchThread = CreateThread(nullptr, 0, ApplyTouchModeThread, nullptr, 0, nullptr);
    if (!touchThread) Wh_Log(L"Edge Touch mode worker could not start.");
}

void StopTouchWorker() {
    if (touchThread) {
        SetEvent(touchStop);
        WaitForSingleObject(touchThread, INFINITE);
        CloseHandle(touchThread);
        touchThread = nullptr;
    }
    if (touchStop) {
        CloseHandle(touchStop);
        touchStop = nullptr;
    }
}

TabSizes* ReadTabSizes(const Byte* tab, TabSizes* buffer) {
    TabSizes* sizes = originalSizes(tab, buffer);
    if (sizes != buffer || Field<const void*>(tab, 0) != tabVtable ||
        sizes->pinned != kOriginalWidth || tab[0x360] != 0) return sizes;

    // The native tab data accessor selects alternate storage in some states.
    // Only the observed primary representation is supported.
    const Byte* owner = tab - 0x18;
    if (Field<const void*>(owner, 0xe50) || owner[0x558 + 0x168] != 1)
        return sizes;

    const auto* style = Field<const Byte*>(tab, 0x910);
    const auto* styleOwner = style ? Field<const Byte*>(style, 0x10) : nullptr;
    const auto* controller = styleOwner ? Field<const Byte*>(styleOwner, 0x550) : nullptr;
    if (!controller) return sizes;
    // Call the same native mode query used by this tab's style. Only its
    // observed horizontal value is eligible. The native getter already uses
    // this chain while producing the original metrics for the validated class.
    auto mode = Field<GetMode>(Field<const void*>(controller, 0), 0x38);
    if (mode(controller) != 1) return sizes;
    sizes->pinned = requestedWidth;
    return sizes;
}

HandleSize* ReadHandleSize(const void* handle, HandleSize* buffer, const void* available) {
    HandleSize* size = originalHandleSize(handle, buffer, available);
    if (size == buffer && Field<const void*>(handle, 0) == grabHandleVtable &&
        size->height == 0 && (size->width == kDefaultDragAreaWidth ||
                              size->width == kNativeTouchDragAreaWidth || size->width < minimumDragAreaWidth)) {
        size->width = minimumDragAreaWidth;
    }
    return size;
}

bool Install(HMODULE module) {
    const auto* base = reinterpret_cast<const Byte*>(module);
    auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
        nt->FileHeader.TimeDateStamp != 0x6b06b3a2 ||
        nt->OptionalHeader.SizeOfImage != 0x17160000 || !VerifiedFile(module))
        return false;

    if (workspaceNameCharacters != kNativeWorkspaceName && !InstallWorkspaceHook(base, nt))
        return false;

    if (minimumDragAreaWidth != kDefaultDragAreaWidth) {
        // The verified image's FrameGrabHandle table has a dedicated preferred-size
        // method. Check the live table entry and complete method before installing.
        constexpr Byte handleSizeHash[] = {
            0xcb, 0x7d, 0xad, 0x68, 0xc5, 0xff, 0xa2, 0xe4, 0xea, 0xa1, 0x24, 0x59, 0xb8, 0xb6, 0x6b, 0xfd,
            0x06, 0x36, 0xf9, 0x65, 0x36, 0xb6, 0x58, 0x05, 0x0f, 0xdd, 0x9c, 0x3e, 0x9b, 0xed, 0xed, 0xef
        };
        grabHandleVtable = base + 0x125ebfc8;
        const Byte* getter = Field<const Byte*>(grabHandleVtable, 0x2b0);
        if (getter != base + 0x3148970 || !MatchesHash(getter, 39, handleSizeHash) ||
            !Wh_SetFunctionHook(const_cast<Byte*>(getter), reinterpret_cast<void*>(ReadHandleSize),
                                reinterpret_cast<void**>(&originalHandleSize))) {
            return false;
        }
    }
    if (requestedWidth == kOriginalWidth) return true;

    const auto dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
    const auto* entries = reinterpret_cast<const RUNTIME_FUNCTION*>(base + dir.VirtualAddress);
    const Byte* getter = nullptr;
    for (size_t n = 0; n < dir.Size / sizeof(*entries); ++n) {
        const auto& entry = entries[n];
        if (entry.EndAddress - entry.BeginAddress != 83) continue;
        const Byte* code = base + entry.BeginAddress;
        if (MatchesHash(code, 83, getterHash)) {
            if (getter) return false;
            getter = code;
        }
    }
    if (!getter) return false;

    // Its only aligned pointer in .rdata is the tab view's size-method slot.
    const auto* sections = IMAGE_FIRST_SECTION(nt);
    for (unsigned n = 0; n < nt->FileHeader.NumberOfSections; ++n) {
        const auto& section = sections[n];
        if (memcmp(section.Name, ".rdata\0\0", 8) != 0) continue;
        const Byte* data = base + section.VirtualAddress;
        for (size_t i = 0x398; i + sizeof(void*) <= section.Misc.VirtualSize;
             i += sizeof(void*)) {
            if (Field<const Byte*>(data, i) == getter) {
                if (tabVtable) return false;
                tabVtable = data + i - 0x398;
            }
        }
    }
    if (!tabVtable) return false;
    return Wh_SetFunctionHook(const_cast<Byte*>(getter),
                              reinterpret_cast<void*>(ReadTabSizes),
                              reinterpret_cast<void**>(&originalSizes));
}

int ReadWidth(PCWSTR setting, int minimum, int maximum, int fallback) {
    PCWSTR saved = Wh_GetStringSetting(setting);
    int width = 0;
    if (!saved || !*saved) {
        // Earlier versions stored widths as DWORDs.
        width = Wh_GetIntSetting(setting);
    } else if (*saved >= L'1' && *saved <= L'9') {
        for (PCWSTR digit = saved; *digit; ++digit) {
            if (*digit < L'0' || *digit > L'9' || width > maximum) {
                width = 0;
                break;
            }
            width = width * 10 + (*digit - L'0');
        }
    }
    if (saved) Wh_FreeStringSetting(saved);
    return width >= minimum && width <= maximum ? width : fallback;
}

DWORD WINAPI WaitForEdge(void*) {
    for (int i = 0; i < 600; ++i) {
        if (WaitForSingleObject(stopEvent, 50) != WAIT_TIMEOUT) return 0;
        HMODULE module = GetModuleHandleW(L"msedge.dll");
        if (module) {
            if (!Install(module) || !Wh_ApplyHookOperations())
                Wh_Log(L"Deferred size hook unavailable.");
            return 0;
        }
    }
    return 0;
}
}  // namespace

BOOL Wh_ModInit() {
    int count = 0;
    wchar_t** args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args) return FALSE;
    bool browser = true;
    for (int i = 1; i < count; ++i) {
        if (wcscmp(args[i], L"--type") == 0 || wcsncmp(args[i], L"--type=", 7) == 0)
            browser = false;
    }
    LocalFree(args);
    if (!browser) return FALSE;
    touchMode = ReadTouchMode();
    requestedWidth = ReadWidth(L"pinnedTabWidth", kMinimumWidth, kOriginalWidth, kOriginalWidth);
    minimumDragAreaWidth = ReadWidth(L"minimumDragAreaWidth", 10, 100, kDefaultDragAreaWidth);
    workspaceNameCharacters = ReadWorkspaceNameLimit();
    if (requestedWidth == kOriginalWidth && minimumDragAreaWidth == kDefaultDragAreaWidth &&
        workspaceNameCharacters == kNativeWorkspaceName) return TRUE;
    HMODULE module = GetModuleHandleW(L"msedge.dll");
    if (module) return Install(module);
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return stopEvent != nullptr;
}

void Wh_ModAfterInit() {
    StartTouchWorker();
    if (stopEvent) {
        setupThread = CreateThread(nullptr, 0, WaitForEdge, nullptr, 0, nullptr);
        if (!setupThread) Wh_Log(L"Deferred initialization unavailable.");
    }
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    TouchMode saved = ReadTouchMode();
    if (saved != touchMode) {
        StopTouchWorker();
        touchMode = saved;
        StartTouchWorker();
    }
    *reload = FALSE;
    return TRUE;
}

void Wh_ModBeforeUninit() {
    StopTouchWorker();
    if (setupThread) {
        SetEvent(stopEvent);
        WaitForSingleObject(setupThread, INFINITE);
    }
}

void Wh_ModUninit() {
    if (setupThread) CloseHandle(setupThread);
    if (stopEvent) CloseHandle(stopEvent);
}
#endif  // WORKSPACE_LABEL_FORMATTER_TEST

