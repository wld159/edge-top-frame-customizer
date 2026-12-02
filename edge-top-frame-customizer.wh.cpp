
// ==WindhawkMod==
// @id              edge-top-frame-customizer
// @name            Edge Top Frame Customizer
// @name:ko-KR      Edge 상단 프레임 사용자 지정
// @description     Adjust pinned tab width and reserve space for dragging the horizontal tab strip on the verified Edge 158 x64 build.
// @description:ko-KR 검증된 Edge 158 x64에서 가로 고정 탭 너비와 창을 끌 수 있는 최소 여백을 조정합니다.
// @version         0.2.4
// @include         msedge.exe
// @architecture    x86-64
// @compilerOptions -lbcrypt -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
For the verified x64 Edge 158.0.4370.45 image. Restart Edge after saving.
Choose 72 DIP for native pinned tabs and 0 for the native drag area.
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
- minimumDragAreaWidth: 0
  $name: Minimum drag area width (DIP)
  $name:ko-KR: 최소 드래그 영역 너비 (DIP)
  $description: Reserve up to 100 DIP beside the horizontal tabs. Set to 0 for the native width. Restart Edge after saving.
  $description:ko-KR: 가로 탭 옆에 최대 100 DIP의 드래그 공간을 확보합니다. 0은 기본 너비입니다. 저장 후 Edge를 재시작하세요.
*/
// ==/WindhawkModSettings==

#include <windhawk_api.h>
#include <bcrypt.h>
#include <shellapi.h>
#include <cstdint>
#include <cstring>

namespace {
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
        size->height == 0 && size->width < minimumDragAreaWidth) {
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

    if (minimumDragAreaWidth > 0) {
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

int ReadPinnedWidth() {
    PCWSTR saved = Wh_GetStringSetting(L"pinnedTabWidth");
    int width = kOriginalWidth;
    if (!saved || !*saved) {
        // Mod versions through 0.2.1 used a DWORD for this field.
        width = Wh_GetIntSetting(L"pinnedTabWidth");
    } else if (saved[0] >= L'0' && saved[0] <= L'9' &&
               saved[1] >= L'0' && saved[1] <= L'9' && saved[2] == L'\0') {
        width = (saved[0] - L'0') * 10 + saved[1] - L'0';
    }
    if (saved) Wh_FreeStringSetting(saved);
    return width >= kMinimumWidth && width <= kOriginalWidth ? width : kOriginalWidth;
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
    requestedWidth = ReadPinnedWidth();
    minimumDragAreaWidth = Wh_GetIntSetting(L"minimumDragAreaWidth");
    if (minimumDragAreaWidth < 0 || minimumDragAreaWidth > 100) minimumDragAreaWidth = 0;
    if (requestedWidth == kOriginalWidth && minimumDragAreaWidth == 0) return TRUE;
    HMODULE module = GetModuleHandleW(L"msedge.dll");
    if (module) return Install(module);
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return stopEvent != nullptr;
}

void Wh_ModAfterInit() {
    if (stopEvent) {
        setupThread = CreateThread(nullptr, 0, WaitForEdge, nullptr, 0, nullptr);
        if (!setupThread) Wh_Log(L"Deferred initialization unavailable.");
    }
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = FALSE;
    return TRUE;  // A new browser process reads the saved settings.
}

void Wh_ModBeforeUninit() {
    if (setupThread) {
        SetEvent(stopEvent);
        WaitForSingleObject(setupThread, INFINITE);
    }
}

void Wh_ModUninit() {
    if (setupThread) CloseHandle(setupThread);
    if (stopEvent) CloseHandle(stopEvent);
}

