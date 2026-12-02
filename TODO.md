# Settings checklist

## Horizontal tabs

- [x] **Pinned tab width** — Set the width of each horizontal, non-split pinned tab from 32 to 72 DIP in 1-DIP steps. The default is 72 DIP. [Verified measurements](docs/test-results.md#023-width-only-settings)
- [ ] **Show only the Workspaces icon (ON/OFF)** — ON hides the workspace name and frees its space for tabs. OFF restores Edge’s native label and spacing. [Checks for short names, long names, and the native icon-only state](docs/workspaces-button-max-width.md#icon-only-toggle-acceptance-checks)
- [ ] **New tab button width** — Adjust the width occupied by the `+` button after the last tab. Keep the glyph at its native size. Verify the clickable left and right edges and the position of the next element.
- [ ] **Tab strip height** — Adjust the height of the horizontal tab row above the address bar. Verify the row height and the vertical centering of tab icons and close buttons.

## Vertical tabs

- [ ] **Collapsed pane width** — Adjust the width of the icon column when the vertical tab pane is collapsed. Measure the shift of the adjacent web content edge at the same window size.
- [ ] **Tab row height** — Adjust the height of each tab row in the expanded pane. With the same tabs and window height, compare how many full rows fit before and after the change.

## Window frame

- [ ] **Minimum drag area width** — Reserve a minimum width of draggable space between the tab strip and the window controls. Fill the strip with tabs, measure the remaining gap, and verify that dragging from it moves the window.
- [ ] **Window control button width** — Apply the selected width to each of the minimize, maximize/restore, and close buttons. Verify each button’s click boundaries and check that hovering over maximize still opens Windows 11 Snap Layouts when enabled. [Microsoft Snap Layouts guidance](https://learn.microsoft.com/en-us/windows/apps/desktop/modernize/ui/apply-snap-layout-menu)
