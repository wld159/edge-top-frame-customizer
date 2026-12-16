// Build with Windhawk's compiler. Its editor stubs never install hooks.
#define WH_MOD
#define WH_EDITING
#include <windhawk_utils.h>
#include <cassert>

static int pinnedValue, dragValue;
static PCWSTR oldPinned, oldDrag;
static int ReadIntStub(PCWSTR key) {
    if (!wcscmp(key, L"pinnedTabWidth")) return pinnedValue;
    assert(!wcscmp(key, L"minimumDragAreaWidth"));
    return dragValue;
}
static PCWSTR ReadStringStub(PCWSTR key) {
    if (!wcscmp(key, L"pinnedTabWidth")) return oldPinned;
    if (!wcscmp(key, L"minimumDragAreaWidth")) return oldDrag;
    if (!wcscmp(key, L"touchMode")) return L"off";
    assert(!wcscmp(key, L"workspaceNameCharacters"));
    return L"0";
}
#define Wh_GetIntSetting ReadIntStub
#define Wh_GetStringSetting ReadStringStub

static int attempts, failAt, applied;
static BOOL RegisterStub(void*, void*, void**) { return ++attempts != failAt; }
static BOOL ApplyStub() { ++applied; return TRUE; }
#define Wh_SetFunctionHook RegisterStub
#define Wh_ApplyHookOperations ApplyStub
#include "../edge-top-frame-customizer.wh.cpp"
#include <cstdio>

namespace {
template<class T>
void Put(Byte* bytes, size_t pos, T value) {
    memcpy(bytes + pos, &value, sizeof(value));
}

void TestPolicy() {
    for (auto& build : builds) {
        Identity id{build.major, 0, build.branch, build.patch, IMAGE_FILE_MACHINE_AMD64,
                    build.timestamp, build.imageSize, build.fileSize};
        id.signedByMicrosoft = true;
        memcpy(id.sha256, build.sha256, sizeof(id.sha256));
        assert(id.classify() == (build.major == 158 ? Policy::Legacy : Policy::Exact));
        id.sha256[0] ^= 1;
        assert(id.classify() == Policy::Mismatch);
        ++id.patch;
        assert(id.classify() == Policy::Patch);
        id.signedByMicrosoft = false;
        assert(id.classify() == Policy::Mismatch);
        id.signedByMicrosoft = true;
        ++id.branch;
        id.patch = build.patch;
        assert(id.classify() == Policy::Unsupported);
        --id.branch;
        id.minor = 1;
        assert(id.classify() == Policy::Unsupported);
        id.minor = 0;
        id.major = 160;
        assert(id.classify() == Policy::Unsupported);
        id.major = build.major;
        id.machine = IMAGE_FILE_MACHINE_ARM64;
        assert(id.classify() == Policy::Unsupported);
    }
}

void TestSettings() {
    auto check = [](int pinned, int drag) {
        auto result = ReadSettings();
        assert(result.pinnedTabWidth == pinned && result.minimumDragAreaWidth == drag);
        assert(result.touchMode == TouchMode::Off && result.workspaceNameCharacters == 0);
    };
    check(72, 42);
    oldPinned = L"60";
    oldDrag = L"15";
    check(60, 15);
    for (int value = -1; value <= 101; ++value) {
        if (!value) continue;
        pinnedValue = dragValue = value;
        check(value >= 32 && value <= 72 ? value : 72,
              value >= 10 && value <= 100 ? value : 42);
    }
    pinnedValue = dragValue = 0;
    for (PCWSTR invalid : {L"", L"0", L"060", L" 60", L"60x", L"999999999999"}) {
        oldPinned = oldDrag = invalid;
        check(72, 42);
    }
}

void TestAmbiguity() {
    Byte bytes[160]{};
    RUNTIME_FUNCTION functions[2]{};
    Image sample;
    sample.base = bytes;
    sample.code = {8, 40};
    sample.readOnly = {48, 112};
    sample.entries = functions;
    sample.count = 2;
    functions[0].BeginAddress = 8;
    functions[0].EndAddress = 14;
    functions[1].BeginAddress = 32;
    functions[1].EndAddress = 38;
    bytes[8] = 0xe8;
    bytes[13] = 0xc3;
    assert(sample.unique("e8?c3") == 8);
    bytes[10] = 42;
    assert(sample.unique("e8?c3") == 8);
    memcpy(bytes + 32, bytes + 8, 6);
    assert(!sample.unique("e8?c3"));
    Put(bytes, 80, uintptr_t{8});
    assert(sample.tableFor(8, 16) == 64);
    Put(bytes, 96, uintptr_t{8});
    assert(!sample.tableFor(8, 16));
    assert(!sample.match(46, "000000"));
}

int mode, nativeWidth;
void TestTabSizes(Layout layout) {
    edge.layout = layout;
    edge.policy = Policy::Patch;
    Byte owner[0xf00]{}, style[32]{}, controller[64]{};
    Byte* tab = owner + 0x18;
    pinOwner = owner;
    tabVtable = tab;
    Put(owner, 0, pinOwner);
    Put(tab, 0, tabVtable);
    Put(tab, layout.style, style);
    Put(style, 0x10, owner);
    Put(owner, 0x550, controller);
    Put(controller, 0, controller);
    Put(controller, 0x38, GetMode([](const void*) { return mode; }));
    originalSizes = [](const Byte*, TabSizes* out) {
        *out = {nativeWidth, 32, 32, 256};
        return out;
    };
    for (int width : {32, 40, 52, 60, 72}) {
        settings.pinnedTabWidth = width;
        for (int flags = 0; flags < 32; ++flags) {
            mode = flags & 1 ? 2 : 1;
            owner[0x558 + 0x168] = !(flags & 2);
            tab[0x360] = !!(flags & 4);
            owner[layout.alternateData] = !!(flags & 8);
            Put(owner, 0, flags & 16 ? nullptr : pinOwner);
            for (int initial : {72, 78, 64}) {
                nativeWidth = initial;
                TabSizes sizes;
                assert(ReadTabSizes(tab, &sizes) == &sizes);
                assert(sizes.pinned == (flags || initial == 64 ? initial : width));
                assert(sizes.minimumActive == 32 && sizes.minimumInactive == 32 && sizes.standard == 256);
            }
        }
    }
}

void TestDrag() {
    grabHandleVtable = &grabHandleVtable;
    originalHandleSize = [](const void*, HandleSize* out, const void*) { return out; };
    for (int width : {10, 15, 100}) {
        settings.minimumDragAreaWidth = width;
        for (int native : {42, 44}) {
            HandleSize size{native, 0};
            ReadHandleSize(&grabHandleVtable, &size, nullptr);
            assert(size.width == width && !size.height);
            size = {native, 8};
            ReadHandleSize(&grabHandleVtable, &size, nullptr);
            assert(size.width == native);
        }
    }
}

std::u16string display;
void TestWorkspace(Layout layout) {
    edge.layout = layout;
    Byte button[0x600]{}, label[0x400]{};
    workspaceButtonVtable = button;
    Put(button, 0, button);
    Put(button, layout.label, label);
    Put(label, 0, label);
    SetLabelText setter = [](void*, const WorkspaceLabelText* value) {
        display.assign(value->data, value->length);
    };
    Put(label, kLabelSetTextSlot, setter);
    workspaceCodeStart = reinterpret_cast<uintptr_t>(setter);
    workspaceCodeEnd = workspaceCodeStart + 1;
    getWorkspaceLabelText = [](const void*, WorkspaceLabelText* text) {
        *text = {display.data(), display.size()};
        return text;
    };
    const char16_t* expected[] = {u"🇰🇷", u"🇰🇷 한", u"🇰🇷 한글"};
    for (int i = 0; i < 3; ++i) {
        settings.workspaceNameCharacters = i;
        display = u"🇰🇷 한글 qA";
        ApplyWorkspaceNameLimit(button);
        assert(display == expected[i]);
        ApplyWorkspaceNameLimit(button);
        assert(display == expected[i]);
    }
}

// Exercise the actual resolver with a private non-executable image. Invalidate
// one candidate at a time by excluding its unwind entry from a private copy.
void TestIsolation(PCWSTR path) {
    FileView file;
    Identity id;
    assert(file.open(path, id));
    HANDLE map = CreateFileMappingW(file.file, nullptr, PAGE_READONLY | SEC_IMAGE_NO_EXECUTE,
                                    0, 0, nullptr);
    assert(map);
    auto* base = static_cast<const Byte*>(MapViewOfFile(map, FILE_MAP_READ, 0, 0, 0));
    Image im;
    assert(im.init(file, id, base, false));
    assert(im.policy == Policy::Exact || im.policy == Policy::Patch);
    auto pins = ResolvePins(im);
    auto drag = ResolveDrag(im);
    auto workspace = ResolveWorkspace(im);
    assert(pins.sizes && drag && workspace.size && ResolveTouch(im));
    edge = im;
    settings.pinnedTabWidth = 72;
    settings.minimumDragAreaWidth = 42;
    settings.workspaceNameCharacters = kNativeWorkspaceName;
    attempts = applied = 0;
    RegisterLayoutHooks(true);
    assert(!attempts && !applied);
    settings.pinnedTabWidth = 60;
    settings.minimumDragAreaWidth = 15;
    settings.workspaceNameCharacters = 0;
    for (failAt = 0; failAt <= 3; ++failAt) {
        attempts = applied = 0;
        RegisterLayoutHooks(failAt != 0);
        assert(attempts == 3 && applied == (failAt != 0));
    }
    auto entries = std::make_unique<RUNTIME_FUNCTION[]>(im.count);
    memcpy(entries.get(), im.entries, im.count * sizeof(*im.entries));
    im.entries = entries.get();
    DWORD targets[] = {pins.sizes.function, drag.function, workspace.size.function,
                       im.unique(kObserve, 119, 20) - 20};
    for (int i = 0; i < 4; ++i) {
        size_t n = 0;
        while (n < im.count && entries[n].BeginAddress != targets[i]) ++n;
        assert(n < im.count);
        DWORD end = entries[n].EndAddress;
        entries[n].EndAddress = targets[i];
        assert(bool(ResolvePins(im).sizes) == (i != 0));
        assert(bool(ResolveDrag(im)) == (i != 1));
        assert(bool(ResolveWorkspace(im).size) == (i != 2));
        assert(bool(ResolveTouch(im)) == (i != 3));
        entries[n].EndAddress = end;
    }
    UnmapViewOfFile(base);
    CloseHandle(map);
}
}  // namespace

int wmain(int argc, wchar_t** argv) {
    TestPolicy();
    TestSettings();
    TestAmbiguity();
    for (auto layout : {layout158, layout159}) {
        TestTabSizes(layout);
        TestWorkspace(layout);
    }
    TestDrag();
    for (int i = 1; i < argc; ++i) TestIsolation(argv[i]);
    printf("Compatibility tests passed. DLL isolation cases: %d\n", (argc - 1) * 4);
    return 0;
}
