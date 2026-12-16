
// ==WindhawkMod==
// @id              edge-top-frame-customizer
// @name            Edge Top Frame Customizer
// @name:ko-KR      Edge 상단 프레임 사용자 지정
// @description     Customize Workspaces labels, pinned tab width, drag areas and Touch mode on supported Edge 158/159 x64 builds.
// @description:ko-KR 지원되는 Edge 158/159 x64에서 Workspace 라벨, 가로 고정 탭 너비, 최소 드래그 영역 너비와 터치 모드를 조정합니다.
// @version         0.3.0
// @include         msedge.exe
// @architecture    x86-64
// @compilerOptions -lbcrypt -lshell32 -lcomctl32 -licu -lversion -lwintrust -lcrypt32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
On compatible Edge x64 builds, Touch mode changes the tab row
and toolbar together through Edge's native browser preference.
Each feature checks its own layout on Edge 158.0.4370.x and 159.0.4402.x.
See Windhawk logs for unsupported layouts. Other families keep native behavior.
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

#ifndef EDGE_INSPECTOR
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
#endif  // EDGE_INSPECTOR

#ifndef WORKSPACE_LABEL_FORMATTER_TEST
#include <windows.h>
#include <bcrypt.h>
#include <wintrust.h>
#include <softpub.h>
#include <wincrypt.h>
#include <cstring>

namespace {
using Byte = unsigned char;

// The same resolver runs in the mod and in the offline inspector. All internal
// addresses are RVAs until their section and the relevant ABI have been checked.
template<typename T> T Field(const void* object, size_t offset) {
    T result;
    memcpy(&result, static_cast<const Byte*>(object) + offset, sizeof(result));
    return result;
}

struct Build {
    WORD major, branch, patch;
    DWORD timestamp, imageSize, fileSize;
    const char* sha256;
};
constexpr Build builds[] = {
    {158, 4370, 45, 0x6b06b3a2, 0x17160000, 385818440,
     "3044a78c1082a84842adc9ce5e6976653b78de79feae08293cf9a2b800b36934"},
    {159, 4402, 55, 0x6b199f09, 0x16eb2000, 383015752,
     "3d6afd3cf1f3aca01482162a7bca5bb1abb258f7163264fc6f3ed4eb10695186"},
};

struct Layout {
    WORD major;
    DWORD style, alternateData, label;
};
constexpr Layout layout158{158, 0x910, 0xe50, 0x568};
constexpr Layout layout159{159, 0x908, 0xe38, 0x560};
constexpr DWORD kPreferredSizeSlot = 0x2b0;
constexpr DWORD kLabelSetTextSlot = 0x3a0;

struct Section {
    DWORD start = 0, size = 0;
    bool contains(DWORD pos, size_t n) const {
        return pos >= start && n <= size && pos - start <= size - n;
    }
};
struct Target {
    DWORD function = 0, table = 0;
    explicit operator bool() const { return function != 0 && table != 0; }
};
struct TouchApi {
    DWORD browser = 0, get = 0, set = 0;
    explicit operator bool() const { return browser && get && set; }
};

bool Hash(const void* bytes, DWORD length, char (&hex)[65]);

bool MicrosoftSigned(PCWSTR path, HANDLE file) {
    WINTRUST_FILE_INFO info{};
    info.cbStruct = sizeof(info);
    info.pcwszFilePath = path;
    info.hFile = file;
    WINTRUST_DATA trust{};
    trust.cbStruct = sizeof(trust);
    trust.dwUIChoice = WTD_UI_NONE;
    trust.dwUnionChoice = WTD_CHOICE_FILE;
    trust.pFile = &info;
    trust.dwStateAction = WTD_STATEACTION_VERIFY;
    trust.dwProvFlags = WTD_CACHE_ONLY_URL_RETRIEVAL;
    GUID action = WINTRUST_ACTION_GENERIC_VERIFY_V2;
    bool valid = false;
    if (WinVerifyTrust(static_cast<HWND>(INVALID_HANDLE_VALUE), &action, &trust) == ERROR_SUCCESS) {
        auto* data = WTHelperProvDataFromStateData(trust.hWVTStateData);
        auto* signer = data ? WTHelperGetProvSignerFromChain(data, 0, FALSE, 0) : nullptr;
        // Pin the issuing Microsoft Code Signing PCA 2024 in the verified
        // chain. Renewed leaf certificates can still be accepted.
        wchar_t publisher[128]{};
        char issuerHash[65];
        auto* issuer = signer && signer->csCertChain >= 2 ? signer->pasCertChain[1].pCert : nullptr;
        valid = issuer && Hash(issuer->pbCertEncoded, issuer->cbCertEncoded, issuerHash) &&
            !strcmp(issuerHash, "3dadfaf812dd1bbaef45834ccbd188f3cd97139e2ed1aca69c2dd63082142f8f") &&
            CertGetNameStringW(signer->pasCertChain[0].pCert, CERT_NAME_ATTR_TYPE, 0,
                const_cast<char*>(szOID_ORGANIZATION_NAME), publisher, ARRAYSIZE(publisher)) &&
            wcscmp(publisher, L"Microsoft Corporation") == 0;
    }
    trust.dwStateAction = WTD_STATEACTION_CLOSE;
    WinVerifyTrust(static_cast<HWND>(INVALID_HANDLE_VALUE), &action, &trust);
    return valid;
}

bool Hash(const void* bytes, DWORD length, char (&hex)[65]) {
    Byte digest[32];
    if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0, (PUCHAR)bytes,
                   length, digest, sizeof(digest)) != 0) return false;
    constexpr char digits[] = "0123456789abcdef";
    for (size_t i = 0; i < sizeof(digest); ++i) {
        hex[i * 2] = digits[digest[i] >> 4];
        hex[i * 2 + 1] = digits[digest[i] & 15];
    }
    hex[64] = 0;
    return true;
}

enum class Policy { Unsupported, Mismatch, Legacy, Exact, Patch };
struct Identity {
    WORD major{}, minor{}, branch{}, patch{}, machine{};
    DWORD timestamp{}, imageSize{}, fileSize{};
    char sha256[65]{};
    bool signedByMicrosoft{};

    Policy classify() const {
        if (machine != IMAGE_FILE_MACHINE_AMD64 || minor != 0) return Policy::Unsupported;
        if (!signedByMicrosoft || !sha256[0]) return Policy::Mismatch;
        for (const auto& b : builds) {
            if (major != b.major || branch != b.branch) continue;
            if (patch != b.patch) return Policy::Patch;
            if (timestamp != b.timestamp || imageSize != b.imageSize ||
                fileSize != b.fileSize || strcmp(sha256, b.sha256)) return Policy::Mismatch;
            return major == 158 ? Policy::Legacy : Policy::Exact;
        }
        return Policy::Unsupported;
    }
};

struct FileView {
    HANDLE file = INVALID_HANDLE_VALUE;
    const Byte* bytes = nullptr;
    ~FileView() {
        if (bytes) UnmapViewOfFile(bytes);
        if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    }
    bool open(PCWSTR path, Identity& id) {
        file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        LARGE_INTEGER size;
        if (file == INVALID_HANDLE_VALUE || !GetFileSizeEx(file, &size) ||
            size.QuadPart < 4096 || size.HighPart) return false;
        id.fileSize = size.LowPart;
        HANDLE mapping = CreateFileMappingW(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
        if (!mapping) return false;
        bytes = static_cast<const Byte*>(MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0));
        CloseHandle(mapping);
        if (!bytes || Field<WORD>(bytes, 0) != IMAGE_DOS_SIGNATURE) return false;
        DWORD pe = Field<DWORD>(bytes, offsetof(IMAGE_DOS_HEADER, e_lfanew));
        if (pe > id.fileSize - sizeof(IMAGE_NT_HEADERS64)) return false;
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(bytes + pe);
        if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
        id.machine = nt->FileHeader.Machine;
        id.timestamp = nt->FileHeader.TimeDateStamp;
        id.imageSize = nt->OptionalHeader.SizeOfImage;
        DWORD length = GetFileVersionInfoSizeW(path, nullptr);
        std::unique_ptr<Byte[]> version(new (std::nothrow) Byte[length]);
        VS_FIXEDFILEINFO* fixed = nullptr;
        UINT count = 0;
        if (!length || !version || !GetFileVersionInfoW(path, 0, length, version.get()) ||
            !VerQueryValueW(version.get(), L"\\", reinterpret_cast<void**>(&fixed), &count) ||
            count < sizeof(*fixed) || fixed->dwSignature != VS_FFI_SIGNATURE) return false;
        id.major = HIWORD(fixed->dwFileVersionMS);
        id.minor = LOWORD(fixed->dwFileVersionMS);
        id.branch = HIWORD(fixed->dwFileVersionLS);
        id.patch = LOWORD(fixed->dwFileVersionLS);
        id.signedByMicrosoft = MicrosoftSigned(path, file);
        return Hash(bytes, id.fileSize, id.sha256);
    }
};

// Each '?' skips exactly one rel32 displacement, never a field, slot, constant
// or opcode. Keep the length and all fixed bytes in the executable comparison.
struct Pattern {
    Byte value[128]{}, mask[128]{};
    DWORD size = 0;
    consteval Pattern(const char* hex) {
        auto digit = [](char c) {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            throw "Invalid hex digit";
        };
        while (*hex) {
            if (*hex == '?') {
                if (size + 4 > sizeof(value)) throw "Pattern too large";
                size += 4;
                ++hex;
            } else {
                value[size] = digit(hex[0]) * 16 + digit(hex[1]);
                mask[size++] = 0xff;
                hex += 2;
            }
        }
    }
    bool matches(const Byte* code) const {
        for (DWORD i = 0; i < size; ++i)
            if ((code[i] & mask[i]) != value[i]) return false;
        return true;
    }
};

struct Image {
    const Byte* base{};
    uintptr_t address{};
    Section code, readOnly, globals;
    const RUNTIME_FUNCTION* entries{};
    size_t count{};
    Policy policy{};
    Layout layout{};

    bool init(const FileView& file, const Identity& id, const Byte* image, bool live) {
        policy = id.classify();
        if (!image || policy == Policy::Mismatch || policy == Policy::Unsupported) return false;
        DWORD pe = Field<DWORD>(file.bytes, offsetof(IMAGE_DOS_HEADER, e_lfanew));
        auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(file.bytes + pe);
        // The loader rewrites ImageBase even in a non-executable SEC_IMAGE view.
        size_t preferred = pe + offsetof(IMAGE_NT_HEADERS64, OptionalHeader.ImageBase);
        size_t after = preferred + sizeof(uintptr_t);
        if (nt->OptionalHeader.NumberOfRvaAndSizes <= IMAGE_DIRECTORY_ENTRY_EXCEPTION ||
            nt->FileHeader.SizeOfOptionalHeader != sizeof(IMAGE_OPTIONAL_HEADER64) ||
            nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC ||
            nt->OptionalHeader.SizeOfHeaders > id.fileSize ||
            nt->OptionalHeader.SizeOfHeaders > id.imageSize ||
            nt->OptionalHeader.SizeOfHeaders < pe + sizeof(*nt) +
                nt->FileHeader.NumberOfSections * sizeof(IMAGE_SECTION_HEADER) ||
            memcmp(image, file.bytes, preferred) ||
            memcmp(image + after, file.bytes + after, nt->OptionalHeader.SizeOfHeaders - after)) return false;
        base = image;
        address = live ? reinterpret_cast<uintptr_t>(image) : Field<uintptr_t>(image, preferred);
        layout = id.major == 158 ? layout158 : layout159;
        auto* sections = IMAGE_FIRST_SECTION(nt);
        Section all{0, id.imageSize};
        for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            const auto& s = sections[i];
            Section range{s.VirtualAddress, s.Misc.VirtualSize};
            if (!all.contains(range.start, range.size)) return false;
            if (!memcmp(s.Name, ".text\0\0\0", 8) && (s.Characteristics & IMAGE_SCN_MEM_EXECUTE))
                code = range;
            if (!memcmp(s.Name, ".rdata\0\0", 8)) readOnly = range;
            if (!memcmp(s.Name, ".data\0\0\0", 8)) globals = range;
        }
        const auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
        if (!code.start || !readOnly.start || !globals.start || !dir.Size ||
            dir.Size % sizeof(*entries) || !all.contains(dir.VirtualAddress, dir.Size)) return false;
        entries = reinterpret_cast<const RUNTIME_FUNCTION*>(base + dir.VirtualAddress);
        count = dir.Size / sizeof(*entries);
        return true;
    }

    DWORD relative(DWORD pos) const {
        if (!code.contains(pos, 4)) return 0;
        int64_t result = int64_t(pos) + 4 + Field<int32_t>(base, pos);
        return result > 0 && result <= UINT32_MAX ? static_cast<DWORD>(result) : 0;
    }
    DWORD slot(DWORD table, DWORD offset) const {
        if (!readOnly.contains(table, offset + 8)) return 0;
        uintptr_t value = Field<uintptr_t>(base, table + offset) - address;
        return value <= UINT32_MAX && code.contains(value, 1) ? DWORD(value) : 0;
    }
    bool match(DWORD pos, const Pattern& pattern) const {
        return code.contains(pos, pattern.size) && pattern.matches(base + pos);
    }
    bool name(DWORD pos, std::string_view text) const {
        return readOnly.contains(pos, text.size() + 1) &&
               !memcmp(base + pos, text.data(), text.size() + 1);
    }
    DWORD unique(const Pattern& pattern, DWORD length = 0, DWORD offset = 0) const {
        if (!length) length = pattern.size;
        if (offset > length || pattern.size > length - offset) return 0;
        DWORD found = 0;
        for (size_t n = 0; n < count; ++n) {
            auto& e = entries[n];
            if (e.EndAddress - e.BeginAddress != length ||
                !code.contains(e.BeginAddress, length) || !match(e.BeginAddress + offset, pattern))
                continue;
            if (found) return 0;
            found = e.BeginAddress + offset;
        }
        return found;
    }
    DWORD tableFor(DWORD function, DWORD offset) const {
        if (!function) return 0;
        DWORD found = 0;
        for (DWORD i = offset; i + 8 <= readOnly.size; i += 8) {
            if (Field<uintptr_t>(base, readOnly.start + i) != address + function) continue;
            if (found) return 0;
            found = readOnly.start + i - offset;
        }
        return found;
    }
    bool hash(DWORD pos, DWORD length, const char* expected) const {
        char actual[65];
        return code.contains(pos, length) && Hash(base + pos, length, actual) &&
               !strcmp(actual, expected);
    }
};

constexpr Pattern kTab158 =
    "56574883ec284889d64889cf488b8910090000488b01488b4008ff15?84c00f85?e8?84c0740de8?84c0"
    "0f84?4889f94889f2e8?4889f04883c4285f5ec3";
constexpr Pattern kTab159 =
    "56574883ec284889d64889cf488b8908090000488b01488b4008ff15?84c00f85?e8?84c0740de8?84c0"
    "0f84?4889f94889f24883c4285f5ee9?";
constexpr Pattern kMetrics158 =
    "56574883ec284889d64889cf488b8110090000488b48088a9760030000e8?8906488b8710090000"
    "488b48088a9760030000e8?894604488b8710090000488b4808e8?894608488b8710090000488b4808"
    "8a9760030000e8?89460c4889f04883c4285f5ec3";
constexpr Pattern kMetrics159 =
    "56574883ec284889d64889cf488b8108090000488b48088a9760030000e8?8906488b8708090000"
    "488b48088a9760030000e8?894604488b8708090000488b4808e8?894608488b8708090000488b4808"
    "8a9760030000e8?89460c4889f04883c4285f5ec3";
constexpr Pattern kOwner =
    "56574883ec284889ce4883c118488d05?66480f6ec0488d05?66480f6ec8660f6cc8f30f7f4e10488d05?"
    "66480f6ec0488d05?66480f6ec8660f6cc8f30f7f0e";
constexpr Pattern kData158 =
    "4889c84883b9500e0000000f85?b9580500004801c8c3";
constexpr Pattern kData159 =
    "4889c84883b9380e0000000f85?b9580500004801c8c3";
constexpr Pattern kFlag =
    "41574156565755534883ec384489c74889d64889cb488b05?4831e04889442430488b01488b4038ff15?"
    "80b868010000010f84?488b4424304831e0488b0d?4839c10f85?4883c4385b5d5f5e415e415fc3";
constexpr Pattern kMode =
    "4883ec28488b4110488b8850050000488b01488b4038ff15?83c0fe83f8030f92c04883c428c3";
constexpr Pattern kDrag =
    "564883ec204889d6b93d000000e8?31c985c00f4ec18906894e044889f04883c4205ec3";
constexpr Pattern kSpace158 =
    "565755534883ec384889d64889cf488b05?4831e0488944243048c70200000000e8?80bfb908000001"
    "0f84?488b4424304831e0488b0d?4839c10f85?4889f04883c4385b5d5f5ec3";
constexpr Pattern kSpace159 =
    "565755534883ec384889d64889cf488b05?4831e0488944243048c70200000000e8?80bfb208000001"
    "0f84?80bfb1080000010f84?488b4424304831e0488b0d?4839c10f85?4889f04883c4385b5d5f5ec3";
constexpr Pattern kReadLabel158 =
    "5657534883ec404489c74889d34889ce488b05?4831e04889442438488b8970050000488b01"
    "488b8098000000b201ff15?488b8e70050000488b01488b80b00000004889da4189f8ff15?"
    "488b8e68050000488d7c24284889fae8?";
constexpr Pattern kReadLabel159 =
    "5657534883ec404489c74889d34889ce488b05?4831e04889442438488b8968050000488b01"
    "488b8098000000b201ff15?488b8e68050000488b01488b80b00000004889da4189f8ff15?"
    "488b8e60050000488d7c24284889fae8?";
constexpr Pattern kGetText =
    "4889d0488b8990030000480fbe512f4885d2780c4883c11848890848895008c3488b5120488b4918ebee";
constexpr Pattern kWriteLabel158 =
    "564883ec404889ce488b05?4831e04889442438488b89680500000f1002488d5424200f2902488b01"
    "488b80a0030000ff15?";
constexpr Pattern kWriteLabel159 =
    "564883ec404889ce488b05?4831e04889442438488b89600500000f1002488d5424200f2902488b01"
    "488b80a0030000ff15?";
constexpr Pattern kTouch158 =
    "488b0d?488b01488b4040ff15?448b842490000000488d0d?488d9424e003000048890a"
    "48c74208120000004889c1e8?";
constexpr Pattern kTouch159 =
    "488b0d?488b01488b4040ff15?448b842490000000488d0d?488d9424d003000048890a"
    "48c74208120000004889c1e8?";
constexpr Pattern kObserve =
    "488b4938488d05?488d54242848890248c7420812000000e8?89c6";
constexpr Pattern kGetInt =
    "4883ec38488b05?4831e048894424300f1002488d5424200f2902e8?488b4c24304831e1488b15?4839ca"
    "0f85?4889c14883c438e9?";
constexpr Pattern kSetInt =
    "5657534883ec604889d64889cf488b05?4831e04889442458488d5c24384889d94489c2e8?0f1006"
    "488d5424200f29024889f94989d8e8?488b4424584831e0488b0d?4839c10f85?4883c4605b5f5ec3";

struct Pins {
    Target sizes;
    DWORD ownerTable = 0;
};
struct Workspace {
    Target size;
    DWORD getText = 0;
};

Pins ResolvePins(const Image& im) {
    if (im.policy == Policy::Legacy) {
        constexpr DWORD fn = 0x1041f00;
        if (!im.code.contains(fn, 83)) return {};
        bool found = false;
        for (size_t i = 0; i < im.count; ++i) {
            const auto& e = im.entries[i];
            if (e.EndAddress - e.BeginAddress == 83 && im.code.contains(e.BeginAddress, 83) &&
                !memcmp(im.base + e.BeginAddress, im.base + fn, 83)) {
                if (found || e.BeginAddress != fn) return {};
                found = true;
            }
        }
        if (!found) return {};
        if (!im.hash(fn, 83, "4d1ff0a0ab3ee52214e9ea89f292deca74ad8677111f7d1b38663fd4f124afa9"))
            return {};
        return {{fn, im.tableFor(fn, 0x398)}, 0};
    }
    const bool newer = im.layout.major == 159;
    DWORD fn = im.unique(newer ? kTab159 : kTab158);
    if (!fn) return {};
    // The last call (158) or tail jump (159) must compute the four fields
    // in order and read the same style and split state as the hook.
    DWORD metrics = im.relative(fn + (newer ? 75 : 69));
    if (!im.match(metrics, newer ? kMetrics159 : kMetrics158)) return {};
    DWORD table = im.tableFor(fn, 0x398);
    DWORD destructor = im.unique(kOwner, 520);
    if (!table || !destructor || im.relative(destructor + 16) != table) return {};
    // The owner and its +0x18 tab view are initialized together. Require
    // the primary data accessor, pinned flag test and style mode query too.
    DWORD owner = im.relative(destructor + 61);
    if (!im.match(im.slot(owner, 0x38), newer ? kData159 : kData158) ||
        !im.unique(kFlag) || !im.unique(kMode)) return {};
    return {{fn, table}, owner};
}

Target ResolveDrag(const Image& im) {
    if (im.policy == Policy::Legacy) {
        constexpr DWORD fn = 0x3148970, table = 0x125ebfc8;
        if (im.slot(table, kPreferredSizeSlot) != fn ||
            !im.hash(fn, 39, "cb7dad68c5ffa2e4eaa12459b8b66bfd0636f96536b658050fdd9c3e9bededef"))
            return {};
        return {fn, table};
    }
    DWORD fn = im.unique(kDrag);
    DWORD table = im.tableFor(fn, kPreferredSizeSlot);
    DWORD destructor = im.slot(table, 0x48);
    if (!table || !im.match(destructor, "56574883ec2889d74889ce488d05?488901") ||
        im.relative(destructor + 14) != table ||
        !im.match(fn + 252, "488d05?488d7c2430") ||
        !im.name(im.relative(fn + 255), "FrameGrabHandle")) return {};
    return {fn, table};
}

Workspace ResolveWorkspace(const Image& im) {
    if (im.policy == Policy::Legacy) {
        if (im.slot(0x1258a9e8, kPreferredSizeSlot) != 0x313c520) return {};
        return {{0x313c520, 0x1258a9e8}, 0xff2f1e};
    }
    const bool newer = im.layout.major == 159;
    DWORD fn = im.unique(newer ? kSpace159 : kSpace158);
    DWORD table = im.tableFor(fn, kPreferredSizeSlot);
    DWORD destructor = im.slot(table, 0x48);
    if (!table || !im.match(destructor, "56574883ec2889d74889cee8?") ||
        im.relative(destructor + 12) != destructor + 56) return {};
    DWORD body = destructor + 56;
    if (!im.match(body, "5657534883ec204889ce488d05?488901") ||
        im.relative(body + 13) != table || !im.match(body + 78, "488d05?488981d8000000"))
        return {};
    DWORD meta = im.slot(im.relative(body + 81), 0x20);
    if (!meta || !im.match(meta + 181, "488d05?488d542438") ||
        !im.name(im.relative(meta + 184), "SpaceworkButton")) return {};
    // Verify both the child read and the native label setter's slot.
    DWORD reader = im.slot(table, 0xb0);
    if (!im.match(reader, newer ? kReadLabel159 : kReadLabel158) ||
        !im.unique(newer ? kWriteLabel159 : kWriteLabel158, 160)) return {};
    DWORD get = im.relative(reader + 101);
    if (!im.match(get, kGetText)) return {};
    return {{fn, table}, get};
}

TouchApi ResolveTouch(const Image& im) {
    if (im.policy == Policy::Legacy) {
        if (!im.hash(0x8256eb6, 62, "3fb756ce74f9fca88be63ace96ee4f5b798b07520377db63943c9a08dfcac483") ||
            !im.hash(0xfe4dfa, 71, "9eea3973503822941fa59cb1efb69a1dee3d1a91b00f45d6d42dadf84719e70f") ||
            !im.hash(0x26364ba, 98, "5800c52907d40a8c0d4a9200aa0ee8b7a88d4f5f39f8fd4111a6755cb5d98526"))
            return {};
        return {0x15a52f00, 0xfe4dfa, 0x26364ba};
    }
    DWORD observer = im.unique(kObserve, 119, 20);
    if (!observer) return {};
    DWORD key = im.relative(observer + 7);
    DWORD get = im.relative(observer + 28);
    if (!im.name(key, "browser.touch_mode") || !im.match(get, kGetInt)) return {};
    const auto& pattern = im.layout.major == 159 ? kTouch159 : kTouch158;
    DWORD handler = 0;
    for (size_t n = 0; n < im.count; ++n) {
        auto& e = im.entries[n];
        DWORD length = e.EndAddress - e.BeginAddress;
        if (length < 10000 || !im.code.contains(e.BeginAddress, length)) continue;
        for (DWORD p = e.BeginAddress; p <= e.EndAddress - pattern.size; ++p) {
            if (im.base[p] != 0x48 || !pattern.matches(im.base + p) ||
                im.relative(p + 31) != key) continue;
            if (handler) return {};
            handler = p;
        }
    }
    if (!handler) return {};
    DWORD browser = im.relative(handler + 3);
    DWORD set = im.relative(handler + 58);
    if (!im.globals.contains(browser, 8) || !im.match(set, kSetInt)) return {};
    return {browser, get, set};
}

}  // namespace

#ifndef EDGE_INSPECTOR
#include <windhawk_api.h>
#include <shellapi.h>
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

struct TabSizes {
    int pinned, minimumActive, minimumInactive, standard;
};
static_assert(sizeof(TabSizes) == 16 && sizeof(void*) == 8);
using GetSizes = TabSizes* (*)(const Byte*, TabSizes*);
using GetMode = int (*)(const void*);
GetSizes originalSizes;
const void* tabVtable;
constexpr int kMinimumWidth = 32;
constexpr int kOriginalWidth = 72;  // The saved default always bypasses this hook.
constexpr int kNativeTouchPinnedWidth = 78;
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

Image edge;
INIT_ONCE imageOnce = INIT_ONCE_STATIC_INIT;
const void* pinOwner;
TouchApi touchApi;

BOOL CALLBACK InspectOnce(PINIT_ONCE, void* module, void**) {
    wchar_t path[32768];
    DWORD length = GetModuleFileNameW(static_cast<HMODULE>(module), path, ARRAYSIZE(path));
    Identity id;
    FileView file;
    if (!length || length >= ARRAYSIZE(path) || !file.open(path, id)) {
        Wh_Log(L"[Compatibility] Could not inspect msedge.dll.");
        return TRUE;
    }
    Wh_Log(L"[Edge] Version=%u.%u.%u.%u Machine=0x%04x", id.major, id.minor,
           id.branch, id.patch, id.machine);
    Image image;
    if (!image.init(file, id, static_cast<const Byte*>(module), true)) {
        Wh_Log(L"[Compatibility] Disabled, %s",
               image.policy == Policy::Unsupported ? L"unsupported family or machine" :
               !id.signedByMicrosoft ? L"Microsoft signature check failed" :
               image.policy == Policy::Mismatch ? L"file identity mismatch" : L"invalid PE image");
        return TRUE;
    }
    edge = image;
    Wh_Log(L"[Compatibility] %s", edge.policy == Policy::Patch ? L"Same-family patch" :
           L"Exact build");
    return TRUE;
}

bool EnsureImage(HMODULE module) {
    return InitOnceExecuteOnce(&imageOnce, InspectOnce, module, nullptr) &&
           edge.base == reinterpret_cast<const Byte*>(module);
}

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
    void* label = Field<void*>(button, edge.layout.label);
    if (!label) return;
    const auto* vtable = Field<const Byte*>(label, 0);
    if (!vtable) return;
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

// Edge's own Touch mode settings handler obtains the browser's Local State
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

    const void* browser = Field<const void*>(request->image, touchApi.browser);
    if (!browser) return FALSE;
    using GetLocalState = void* (*)(const void*);
    const void* table = Field<const void*>(browser, 0);
    if (!table) return FALSE;
    auto localState = Field<GetLocalState>(table, 0x40);
    if (!localState) return FALSE;
    void* prefs = localState(browser);
    if (!prefs) return FALSE;

    constexpr char key[] = "browser.touch_mode";
    const PreferenceName name{key, sizeof(key) - 1};
    using GetInteger = int (*)(const void*, const PreferenceName*);
    using SetInteger = void (*)(void*, const PreferenceName*, int);
    auto get = reinterpret_cast<GetInteger>(request->image + touchApi.get);
    auto set = reinterpret_cast<SetInteger>(request->image + touchApi.set);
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
    if (!module) {
        Wh_Log(L"[TouchMode] msedge.dll unavailable.");
        return 0;
    }
    if (!EnsureImage(module)) return 0;
    touchApi = ResolveTouch(edge);
    if (!touchApi) {
        Wh_Log(L"[TouchMode] Disabled, preference validation failed.");
        return 0;
    }
    auto* image = reinterpret_cast<Byte*>(module);
    // PrefService runs on the browser UI thread. The private message dispatches
    // the setter there without navigating a tab or interacting with controls.
    TouchRequest request{image, touchMode, RegisterWindowMessageW(L"EdgeTopFrameCustomizer.TouchMode")};
    if (WaitForSingleObject(touchStop, 0) != WAIT_TIMEOUT) return 0;
    if (!request.message || !WindhawkUtils::SetWindowSubclassFromAnyThread(
            window, SetTouchPreference, reinterpret_cast<DWORD_PTR>(&request))) {
        Wh_Log(L"[TouchMode] Could not dispatch to the browser UI thread.");
        return 0;
    }
    const LRESULT applied = SendMessageW(window, request.message, reinterpret_cast<WPARAM>(&request), 0);
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, SetTouchPreference);
    Wh_Log(L"[TouchMode] %s", applied ? L"Applied" : L"Preference could not be confirmed");
    return 0;
}

void StartTouchWorker() {
    if (touchMode == TouchMode::Follow) {
        Wh_Log(L"[TouchMode] Native setting.");
        return;
    }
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
        tab[0x360] != 0 || (sizes->pinned != kOriginalWidth &&
        (edge.policy == Policy::Legacy || sizes->pinned != kNativeTouchPinnedWidth))) return sizes;

    // The native tab data accessor selects alternate storage in some states.
    // Only the observed primary representation is supported.
    const Byte* owner = tab - 0x18;
    if ((pinOwner && Field<const void*>(owner, 0) != pinOwner) ||
        Field<const void*>(owner, edge.layout.alternateData) || owner[0x558 + 0x168] != 1)
        return sizes;

    const auto* style = Field<const Byte*>(tab, edge.layout.style);
    const auto* styleOwner = style ? Field<const Byte*>(style, 0x10) : nullptr;
    const auto* controller = styleOwner ? Field<const Byte*>(styleOwner, 0x550) : nullptr;
    if (!controller) return sizes;
    // Call the same native mode query used by this tab's style. Only its
    // observed horizontal value is eligible. The native getter already uses
    // this chain while producing the original metrics for the validated class.
    const void* table = Field<const void*>(controller, 0);
    if (!table) return sizes;
    auto mode = Field<GetMode>(table, 0x38);
    if (!mode || mode(controller) != 1) return sizes;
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

template<class Function>
bool RegisterTarget(PCWSTR feature, Target target, Function hook, Function& original, int setting) {
    if (!target) {
        Wh_Log(L"[%s] Disabled, layout validation failed.", feature);
        return false;
    }
    if (!Wh_SetFunctionHook(const_cast<Byte*>(edge.base + target.function),
                            reinterpret_cast<void*>(hook), reinterpret_cast<void**>(&original))) {
        Wh_Log(L"[%s] Disabled, registration failed.", feature);
        return false;
    }
    Wh_Log(L"[%s] Registered, setting=%d", feature, setting);
    return true;
}

void RegisterLayoutHooks(bool deferred) {
    const bool pins = requestedWidth != kOriginalWidth;
    const bool drag = minimumDragAreaWidth != kDefaultDragAreaWidth;
    const bool workspace = workspaceNameCharacters != kNativeWorkspaceName;
    // Resolve every requested target before any prologue can be hooked.
    const Pins p = pins ? ResolvePins(edge) : Pins{};
    const Target d = drag ? ResolveDrag(edge) : Target{};
    const Workspace w = workspace ? ResolveWorkspace(edge) : Workspace{};
    bool queued = false;
    if (pins) {
        tabVtable = edge.base + p.sizes.table;
        pinOwner = p.ownerTable ? edge.base + p.ownerTable : nullptr;
        queued |= RegisterTarget(L"PinnedTabs", p.sizes, ReadTabSizes, originalSizes, requestedWidth);
    }
    if (drag) {
        grabHandleVtable = edge.base + d.table;
        queued |= RegisterTarget(L"DragArea", d, ReadHandleSize, originalHandleSize, minimumDragAreaWidth);
    }
    if (workspace) {
        workspaceButtonVtable = edge.base + w.size.table;
        workspaceCodeStart = reinterpret_cast<uintptr_t>(edge.base + edge.code.start);
        workspaceCodeEnd = workspaceCodeStart + edge.code.size;
        getWorkspaceLabelText = reinterpret_cast<GetLabelText>(const_cast<Byte*>(edge.base) + w.getText);
        queued |= RegisterTarget(L"Workspaces", w.size, ReadWorkspacePreferredSize,
                                 originalWorkspacePreferredSize, workspaceNameCharacters);
    }
    // Windhawk applies registrations made during Wh_ModInit automatically.
    if (deferred && queued) {
        if (Wh_ApplyHookOperations()) Wh_Log(L"[Compatibility] Deferred hooks applied.");
        else Wh_Log(L"[Compatibility] Deferred hook application failed.");
    }
}

void Install(HMODULE module, bool deferred) {
    if (EnsureImage(module)) RegisterLayoutHooks(deferred);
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
        if (HMODULE module = GetModuleHandleW(L"msedge.dll")) {
            Install(module, true);
            return 0;
        }
    }
    Wh_Log(L"[Compatibility] Timed out waiting for msedge.dll.");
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
    if (requestedWidth == kOriginalWidth) Wh_Log(L"[PinnedTabs] Native setting.");
    if (minimumDragAreaWidth == kDefaultDragAreaWidth) Wh_Log(L"[DragArea] Native setting.");
    if (workspaceNameCharacters == kNativeWorkspaceName) Wh_Log(L"[Workspaces] Native setting.");
    if (requestedWidth == kOriginalWidth && minimumDragAreaWidth == kDefaultDragAreaWidth &&
        workspaceNameCharacters == kNativeWorkspaceName) return TRUE;
    HMODULE module = GetModuleHandleW(L"msedge.dll");
    if (module) {
        Install(module, false);
        return TRUE;
    }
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
#endif  // EDGE_INSPECTOR
#endif  // WORKSPACE_LABEL_FORMATTER_TEST

