#define EDGE_INSPECTOR
#include "../edge-top-frame-customizer.wh.cpp"
#include <cstdio>

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) return 2;
    Identity id;
    FileView file;
    if (!file.open(argv[1], id)) return 3;

    // Map PE sections for relative address resolution without running any DLL code.
    HANDLE map = CreateFileMappingW(file.file, nullptr, PAGE_READONLY | SEC_IMAGE_NO_EXECUTE,
                                    0, 0, nullptr);
    const auto* base = map ? static_cast<const Byte*>(MapViewOfFile(map, FILE_MAP_READ, 0, 0, 0))
                           : nullptr;
    Image image;
    bool ready = image.init(file, id, base, false);
    auto policy = id.classify();
    const char* status = policy == Policy::Unsupported ? "unsupported-family-or-machine" :
                         policy == Policy::Mismatch ? "identity-mismatch" :
                         !ready ? "invalid-image" :
                         policy == Policy::Family ? "same-family-build" :
                         policy == Policy::Patch ? "same-family-patch" : "exact";
    auto result = [ready](bool pass) {
        return !ready ? "blocked" : pass ? "matched" : "recheck";
    };
    printf("{\"Version\":\"%u.%u.%u.%u\",\"Machine\":\"0x%04x\","
           "\"MicrosoftSigned\":%s,\"FileSize\":%lu,\"TimeDateStamp\":\"0x%08lx\","
           "\"SizeOfImage\":\"0x%08lx\",\"SHA256\":\"%s\",\"Policy\":\"%s\","
           "\"PinnedTabs\":\"%s\",\"DragArea\":\"%s\",\"Workspaces\":\"%s\",\"TouchMode\":\"%s\"}\n",
           id.major, id.minor, id.branch, id.patch, id.machine,
           id.signedByMicrosoft ? "true" : "false", id.fileSize, id.timestamp,
           id.imageSize, id.sha256, status, result(ready && ResolvePins(image).sizes),
           result(ready && ResolveDrag(image)), result(ready && ResolveWorkspace(image).size),
           result(ready && ResolveTouch(image)));
    if (base) UnmapViewOfFile(base);
    if (map) CloseHandle(map);
    return 0;
}
