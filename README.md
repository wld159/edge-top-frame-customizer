# Edge Top Frame Customizer

Choose Edge Touch mode, shorten Workspaces labels, adjust pinned tab width and reserve space to drag the window from the horizontal tab strip. Version **0.4.0** checks each feature separately on Windows x64 with Edge **158.0.4370.x** or **159.0.x.x**. Choose **32–72 DIP** per pinned tab and **10–100 DIP** for the drag area. A DIP is a device-independent pixel. [Compatibility and Microsoft references](docs/compatibility.md) | [Settings checklist](TODO.md)

## After an Edge update

All four features passed [offline checks](docs/compatibility.md) on Edge 158.0.4370.61 and 159.0.4402.55, and on Edge Dev 159.0.4378.0 and 159.0.4393.0. Live verification of the 0.4.0 hooks is pending. Earlier screenshots and applied measurements below use 158.0.4370.45.

- When upgrading the mod, replace the local mod source, compile and restart Edge. The mod reads older decimal width strings when an integer is unavailable. Check the values in Windhawk after upgrading and save them as integers.
- On Edge 159.0, a change in the third or fourth version number triggers per-feature checks. Only features with a unique match can run. Edge 158 remains limited to 158.0.4370.x. Other families keep Edge's native behavior.
- To check an update, run [Test-EdgeCompatibility.ps1](tools/Test-EdgeCompatibility.ps1) from 64-bit PowerShell. Add `-Json` for a machine-readable report. Check Windhawk logs for runtime registration errors.

## Which part of Edge changes?

The capture below shows three pinned tabs (globe icons) between the tab menu on the left and the regular tab labeled `WIDTH-NORMAL`. The width setting changes the horizontal layout bounds of each of those three pinned tabs. The regular tab moves left as the pinned tabs take up less space.

![Edge tab strip at native width showing the tab menu, three pinned globe icons and the regular tab labeled WIDTH-NORMAL.](docs/baseline-tab-strip.png)

### Pinned tab width (`pinnedTabWidth`)

Enter an integer from **32 to 72**. An invalid value falls back to 72. **72 DIP** selects the native width. On the two newly inspected builds, this measured 72 DIP with Touch mode off and 78 DIP with it on. At **40 DIP**, each pinned tab uses 32 DIP less. With three pinned tabs, the first regular tab moves **96 DIP left** and keeps its measured width of 256 DIP. At the minimum of 32 DIP, adjacent 16-DIP icons overlap slightly in the tested layout.

The diagram compares the native **72 DIP** layout with a saved width of **40 DIP**. Letters A–C mark pinned tabs. The green bracket measures the full width of tab A, including its overlap with its neighbor.

![At 72 DIP the first regular tab starts at 204 DIP. At 40 DIP it starts at 108 DIP, moving 96 DIP to the left.](docs/pinned-tab-settings.svg)

| Width per pinned tab | First regular tab, from window left | Space gained with three pinned tabs |
| ---: | ---: | ---: |
| 72 DIP (default) | 204 DIP | 0 DIP |
| 52 DIP | 144 DIP | 60 DIP |
| 40 DIP | 108 DIP | 96 DIP |
| 32 DIP | 84 DIP | 120 DIP |

The diagram uses measurements from Edge at 200% scaling with three horizontal, non-split pinned tabs and one regular tab. The pinned-width setting applies to horizontal, non-split pinned tabs. [Measurement records and captures (Korean)](docs/test-results.md)

### Minimum drag area width (`minimumDragAreaWidth`)

In Windhawk's **Settings**, enter an integer from **10 to 100** for **Minimum drag area width (DIP)**, save and restart Edge. Choose **10 DIP** to leave more room for tabs on a crowded strip or **100 DIP** for a wider grip. A window with fewer tabs can have additional draggable space. **42 DIP** restores Edge's native handle, which measures **42 DIP with Touch mode off** and **44 DIP with it on** on the verified build. Missing values, the old native setting of 0 and out-of-range values use this default.

With 28 tabs open, the draggable area measured 10, 42 and 100 DIP at the corresponding settings, both before and after narrowing the window from 825 to 690 DIP. Dragging from inside each area moved the window. [Normal-launch measurements](docs/test-results.md#025-drag-width-and-restore)

### Edge Touch mode

In Windhawk, open **Edge Top Frame Customizer → Settings → Edge Touch mode**, choose **On** or **Off**, and save. The dropdown shows the saved choice and the measured heights for that layout. **Use Edge's setting** (default) leaves the browser in control, including a mode you previously selected.

| Windhawk choice | Horizontal tab row | Address toolbar |
| --- | ---: | ---: |
| On | 47 DIP | 52 DIP |
| Off | 41 DIP | 40 DIP |

Edge Touch mode changes the browser layout, including button hit areas. Saving On or Off updates Edge's native `browser.touch_mode` preference in the browser process. Open windows adopt the layout immediately, and Edge saves the choice for subsequent launches. [Measured heights and icon alignment](docs/tab-strip-height.md)

### Workspaces name characters

In Windhawk's **Settings**, set **Workspaces name characters** to **0**, **1** or **2**, then restart Edge. The button shows the workspace emoji alone at 0, or the emoji, a space, and up to the selected number of characters in their original case. The workspace's saved name, hover tooltip and accessible name retain the full name. Select **Use Edge's label** and restart Edge to restore the default display.

[Normal-launch measurements and captures](docs/workspaces-windhawk.md)

## Install and apply

1. In Windhawk, create a local mod, replace its source with [edge-top-frame-customizer.wh.cpp](edge-top-frame-customizer.wh.cpp), then compile it with **Ctrl+B** and enable it. The local mod ID is `local@edge-top-frame-customizer`.
2. To compare positions, start at 72 DIP with three pinned tabs followed by one regular tab. Note the regular tab's starting position. In the mod's **Settings**, enter the **Pinned tab width (DIP)** you want and save.
3. Save your work in open tabs. When ready, enter `edge://restart` in Edge's address bar. Compare at the same window size. If the initial layout still shows 72 DIP, resize the window once and return it to its previous size. [Microsoft's Edge restart instructions](https://learn.microsoft.com/en-us/ecdn/how-to/disable-mdns)

**Upgrading from 0.2.2.** Your saved width takes effect on the next Edge restart, even if you previously enabled diagnostic mode. To keep the native layout, select **72 DIP** before restarting.

### Optional Windows settings window

To adjust pinned tabs or the minimum drag area with the local mod installed, run the following from the repository directory in Windows PowerShell. The helper uses English by default and Korean on systems with a Korean display language.

```powershell
powershell.exe -NoProfile -STA -File .\settings.ps1
```

**Apply drag width** saves the selected drag area width. **Restore default (42 DIP)** saves 42 DIP for the drag area only. Restart Edge to apply either change.

For pinned tabs, **Apply** saves the selected width. **Restore 72 DIP** saves the native width. Both buttons show the restart and verification instructions after saving. Windows may request administrator approval to write the mod settings. The mod accepts valid integer settings from version 0.2.1 and falls back to 72 DIP for a malformed or out-of-range saved value. [Settings helper](settings.ps1)

## Engineering records

- [Build compatibility and verification procedure](docs/compatibility.md)
- [Builds, acceptance tests and measured tab positions (Korean)](docs/test-results.md)
- [Edge binary, symbol and ABI investigation (Korean)](docs/symbol-investigation.md)
