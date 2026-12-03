#define WORKSPACE_LABEL_FORMATTER_TEST
#include "../edge-top-frame-customizer.wh.cpp"

int main() {
    struct Example {
        std::u16string_view emoji;
        std::u16string_view name;
        uint32_t limit;
        std::u16string_view expected;
    };
    const Example examples[] = {
        {u"📽️", u"Qa Bay", 0, u"📽️"},
        {u"📽️", u"Qa Bay", 1, u"📽️ Q"},
        {u"📽️", u"Qa Bay", 2, u"📽️ Qa"},
        {u"📽️", u"qA Bay", 2, u"📽️ qA"},
        {u"📽️", u"qA", 99, u"📽️ qA"},
        {u"📽️", u"e\u0301👩‍💻X", 1, u"📽️ e\u0301"},
        {u"📽️", u"e\u0301👩‍💻X", 2, u"📽️ e\u0301👩‍💻"},
        {u"📽️", u"👩‍💻", 3, u"📽️ 👩‍💻"},
        {u"📽️", u"🇰🇷ABC", 1, u"📽️ 🇰🇷"},
        {u"📽️", u"각x", 1, u"📽️ 각"},
        {u"📽️", u"", 9, u"📽️"},
        {u"", u"Ali", 1, u"A"},
        {u"", u"Ali", 0, u""},
        {u"🏳️‍🌈", u":A", 2, u"🏳️‍🌈 :A"},
        {u"📽️", u"ABC", UINT32_MAX, u"📽️ ABC"}
    };
    for (const auto& item : examples) {
        const auto actual = FormatWorkspaceButtonLabel(item.emoji, item.name, item.limit);
        if (!actual || *actual != item.expected) {
            return 1;
        }
    }
    if (WorkspaceNameLimit(L"") != kNativeWorkspaceName ||
        WorkspaceNameLimit(L"edge") != kNativeWorkspaceName ||
        WorkspaceNameLimit(L"3") != kNativeWorkspaceName ||
        WorkspaceNameLimit(L"00") != kNativeWorkspaceName ||
        WorkspaceNameLimit(L"0") != 0 ||
        WorkspaceNameLimit(L"1") != 1 ||
        WorkspaceNameLimit(L"2") != 2) {
        return 1;
    }
    if (!StartsWithWorkspaceEmoji(u"📽️") || !StartsWithWorkspaceEmoji(u"🇰🇷") ||
        !StartsWithWorkspaceEmoji(u"1️⃣") || StartsWithWorkspaceEmoji(u"") ||
        StartsWithWorkspaceEmoji(u"QA") || StartsWithWorkspaceEmoji(u"1")) {
        return 1;
    }
    return 0;
}
