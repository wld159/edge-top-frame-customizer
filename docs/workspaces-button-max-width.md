# Workspaces button width on Edge 158

**The normal-launch Windhawk setting remains open.** On Edge 158.0.4370.45 x64, a 96 DIP maximum moved the first tab 129 DIP left in a workspace with a long name. The native UI inspector also had to change the label's elision mode to draw an ellipsis. The installed Windhawk 0.2.3 mod produced the ordinary-launch baseline below.

## Measurements

On December 2, 2026, the signed-out test profile opened **Search tabs → Manage workspaces → New workspace → Create blank workspace**. It created two real workspaces, `QA` and `QA Workspaces width measurement ABCDEFGHIJKLMNOPQRSTUVWXYZ`. The icon-only button was measured in the default window while the workspace menu was open. Workspaces were available in this isolated profile without an account sign-in. [Microsoft's Workspaces guide](https://support.microsoft.com/en-us/edge/getting-started-with-microsoft-edge-workspaces)

The restored window measured 1800 × 1180 physical pixels at 192 DPI. All table values are DIP. First-tab x is the distance from the window's left edge to the first horizontal tab's UI Automation boundary. Both runs used one regular tab. The ordinary run had the Windhawk engine and the installed `local@edge-top-frame-customizer` 0.2.3 DLL loaded. A separate inspector run reproduced the baseline, then changed the native button's `MaxSize` from `225x32` to `96x32`, preserving its height.

| Workspace button | Ordinary width | Ordinary first-tab x | Inspector width at 96 DIP | Inspector first-tab x | Visible label at 96 DIP |
| --- | ---: | ---: | ---: | ---: | --- |
| Icon only | 32 | 75 | 32 | 75 | Workspace icon only |
| Short name | 53 | 96 | 53 | 96 | ✨ QA |
| Long name | 225 | 268 | 96 | 139 | Faded with the native label setting. 📁 QA Work… with tail ellipsis. |

The first tab stayed 256 DIP wide in all three states. Restoring the long button's native settings returned its width to 225 DIP and first-tab x to 268 DIP. The accessibility name retained the full workspace name at both widths.

### Same long name at 96 DIP

With the native `FADE_TAIL` label setting, the last visible characters faded at the edge of the button.

![Actual Edge capture with the workspace name fading at the 96 DIP limit.](workspaces-button-width-only.png)

Changing the child label's `ElideBehavior` to `ELIDE_TAIL` drew the ellipsis at the same first-tab position.

![Actual Edge capture with the workspace label reading QA Work followed by an ellipsis.](workspaces-button-ellipsis.png)

## What remains for a Windhawk implementation

The inspector exposed `MaxSize` on `SpaceworkButton` and `ElideBehavior` on its child label. The existing Windhawk hook receives a tab's size record and writes its pinned width. Reaching the workspace button and its label requires a separate entry point. Checking all 37 named exports on the verified Edge DLL found no workspace view or label-sizing setter. A callable entry point for ordinary Edge launches remains unidentified. [Existing Windhawk hook](../edge-top-frame-customizer.wh.cpp)

A feature build still needs to apply the selected cap and tail ellipsis to a long workspace name as the active workspace changes. Repeat the three rows after an ordinary restart with that build loaded, check the short and icon-only labels, and confirm that restoring the default returns the native layout and label behavior. The 96 DIP value was chosen for this comparison.

All live runs used the shared desktop lock and disposable profiles. An initial test with a copied browser encountered a renderer `STATUS_ACCESS_DENIED`. The table uses the installed executable with isolated profiles. Each run used the existing Windhawk registration and cleaned up its test processes and profile.
