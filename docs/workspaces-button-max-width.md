# Workspaces button width on Edge 158

This report records the earlier width-cap experiment. On Edge 158.0.4370.45 x64, a 96 DIP maximum moved the first tab 129 DIP left in a workspace with a long name. The native UI inspector also had to change the label's elision mode to draw an ellipsis. The installed Windhawk 0.2.3 mod produced the ordinary-launch baseline below.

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

## Limits of the width-cap experiment

The inspector exposed `MaxSize` on `SpaceworkButton` and `ElideBehavior` on its child label. The existing Windhawk hook receives a tab's size record and writes its pinned width. Reaching the workspace button and its label requires a separate entry point. Checking all 37 named exports on the verified Edge DLL found no workspace view or label-sizing setter. A callable entry point for ordinary Edge launches remains unidentified. [Existing Windhawk hook](../edge-top-frame-customizer.wh.cpp)

All live runs used the shared desktop lock and disposable profiles. An initial test with a copied browser encountered a renderer `STATUS_ACCESS_DENIED`. The table uses the installed executable with isolated profiles. Each run used the existing Windhawk registration and cleaned up its test processes and profile.

## Icon-only toggle acceptance checks

In a regular Edge launch with Windhawk and no PDB, record the visible label and first-tab position for a short workspace name, a long workspace name, and the default window with the native icon-only button visible. Use the same window size and DPI throughout.

- **ON** — Switch between the two named workspaces. Each button shows only its icon, and the first tab starts at the same position for both names.
- **OFF** — Switch back to Edge's native display. Each workspace shows its original label and the first tab returns to its recorded position for that workspace.
- **Both settings** — Open the Workspaces menu from the button. In the native icon-only state, verify that the icon and first-tab position match the baseline.

## Icon-only tests during ordinary launches

On December 2, 2026, Edge 158.0.4370.45 x64 loaded Windhawk and the installed 0.2.3 mod in a signed-out disposable profile. At 96 DPI in an 1800 × 1180 px window, the Workspaces menu switched between `QA` and `Workspaces icon display acceptance ABCDEFGHIJKLMNOPQRSTUVWXYZ`. Each workspace had one regular tab. All x positions are DIP from the left edge of the window.

| Active workspace | Button width | First-tab x | Main Workspaces menu |
| --- | ---: | ---: | --- |
| Short name | 53 | 97 | Opened |
| Long name | 225 | 269 | Opened |

The switch back to each workspace reproduced its original label and position. Two isolated runs with the native `browser.show_toolbar_spacework_button` preference set to false and true produced the same named-button widths and first-tab positions. A separate launch requesting `msCircularWorkspacesButton` also produced the same measurements.

Pinning the active long-name workspace introduced a separate 30 DIP shortcut beside the 30 DIP main menu button. The first tab moved to x = 110. Clicking the shortcut did not open the Workspaces menu. With only the long workspace pinned, switching to the unpinned short workspace showed its 53 DIP name button beside the shortcut and put the first tab at x = 133.

With both workspaces pinned, the row contained a menu button and two workspace shortcuts. The first tab started at x = 144 for both names, 47 DIP farther right than the native short-name layout. After unpinning both, the short and long labels returned and first-tab x returned to 97 and 269 respectively. A different local page title in each workspace confirmed every switch. The main button opened the workspace menu in all four states. Pinning would change the user's saved shortcuts as well as the button layout. [Edge 158 workspace pinning](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-relnote-stable-channel)

Windows UI Automation reported a native window handle of zero on the main button. Its two reported control patterns, `ExpandCollapse` and `ScrollItem`, expose menu expansion and scrolling into view. Neither offers a label or layout setter. The existing pinned-tab hook receives the tab's size record. The sources examined do not identify a callable PDB-free entry point that updates the button label and recomputes its width during an ordinary launch. The icon-only Windhawk toggle and its ON/OFF acceptance checks remain open. [ExpandCollapse](https://learn.microsoft.com/en-us/windows/win32/api/uiautomationclient/nn-uiautomationclient-iuiautomationexpandcollapsepattern) · [ScrollItem](https://learn.microsoft.com/en-us/windows/win32/api/uiautomationclient/nn-uiautomationclient-iuiautomationscrollitempattern)
