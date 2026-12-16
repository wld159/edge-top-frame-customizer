# Settings checklist

## 0.4.0

- [x] **Edge 159.0.x.x compatibility** — Check Microsoft signatures and validate each feature independently across build series. [Offline checks](docs/compatibility.md) passed on 4378, 4393 and 4402.
- [ ] **Live verification** — Confirm the 0.4.0 hooks in an isolated Edge profile with a separate Windhawk registration.

## Horizontal tabs

- [x] **Pinned tab width** — Set the width of each horizontal, non-split pinned tab from 32 to 72 DIP in 1-DIP steps. The default is 72 DIP. [Verified measurements](docs/test-results.md#023-width-only-settings)
- [x] **Workspaces button name length** — Show only the emoji or show the emoji and up to one or two characters of a saved workspace name. The 0.2.7 normal-launch test preserved capitalization, the full hover tooltip, and the full accessible name. [Measurements](docs/workspaces-windhawk.md) · [Rename follow-up](https://github.com/wld159/edge-top-frame-customizer/issues/3)
- [ ] ~~**New tab button width** — Adjust the width occupied by the `+` button after the last tab.~~ Dropped as unnecessary. In the isolated Edge 158 trial, reducing the single button from 32 to 24 DIP freed 8 DIP per tab strip and narrowed its click target by the same amount.
- [x] **Tab strip height via Edge Touch mode** — Choose On or Off in Windhawk Settings. On the verified build the tab row measures 47 or 41 DIP, respectively, and the address toolbar changes with it. [Row height and vertical centering](docs/tab-strip-height.md)

## Vertical tabs

- [ ] ~~**Collapsed pane width** — Adjust the width of the icon column when the vertical tab pane is collapsed.~~ Currently infeasible on Edge 158.0.4370.45 x64 through the available settings. Chromium fixes its collapsed width at 56 DIP. Edge kept its 41-DIP column and its web content edge stayed at the same position when the saved Chromium width changed from 160 to 320 DIP. [Chromium vertical tab widths](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/tabs/vertical_tab_strip_state.h#17)
- [ ] ~~**Tab row height** — Adjust the height of each tab row in the expanded pane.~~ : Currently infeasible on Edge 158.0.4370.45 x64. The public interfaces checked expose no row-height setting. With 24 ordinary tabs in a 377-DIP viewport, the 24-DIP inspector layout fit 13 full rows. Resizing the window or restarting Edge restored 32-DIP rows and 10 full rows. [Vertical tabs policy](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies/verticaltabsallowed)

## Window frame

- [x] **Minimum drag area width** — Choose 10–100 DIP beside the horizontal tabs. The default is 42 DIP. With 28 tabs open, the window moved at all three tested settings at both 825 and 690 DIP. [Normal-launch measurements](docs/test-results.md#025-drag-width-and-restore)
- [ ] ~~**Window control button width** — Apply the selected width to each of the minimize, maximize/restore, and close buttons.~~ : Currently infeasible on Edge 158.0.4370.45 x64. Edge kept all three buttons and their click targets 46 DIP wide in both restored and maximized windows when the Windows caption width was set to 60 DIP. Click boundaries and Snap Layouts at 60 DIP remain unverified. [Microsoft Snap Layouts guidance](https://learn.microsoft.com/en-us/windows/apps/desktop/modernize/ui/apply-snap-layout-menu)
