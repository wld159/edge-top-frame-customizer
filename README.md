# Edge Top Frame Customizer

Adjust pinned tab width and reserve space to drag the window from Microsoft Edge's horizontal tab strip. Version **0.2.4** supports **Windows 11 x64, Edge 158.0.4370.45** (verified binary), and **Windhawk 1.7.3**. Choose **32–72 DIP** per pinned tab and up to **100 DIP** for the drag area. A DIP is a device-independent pixel. [Compatibility and Microsoft references](docs/compatibility.md) | [Settings checklist](TODO.md)

## Which part of Edge changes?

The capture below shows three pinned tabs (globe icons) between the tab menu on the left and the regular tab labeled `WIDTH-NORMAL`. The width setting changes the horizontal layout bounds of each of those three pinned tabs. The regular tab moves left as the pinned tabs take up less space.

![Edge tab strip at native width showing the tab menu, three pinned globe icons and the regular tab labeled WIDTH-NORMAL.](docs/baseline-tab-strip.png)

### Pinned tab width (`pinnedTabWidth`)

Choose an integer from **32 to 72**. **72 DIP** is the default and the measured native width on this build. At **40 DIP**, each pinned tab uses 32 DIP less. With three pinned tabs, the first regular tab moves **96 DIP left** and keeps its measured width of 256 DIP. At the minimum of 32 DIP, adjacent 16-DIP icons overlap slightly in the tested layout.

The diagram compares the native **72 DIP** layout with a saved width of **40 DIP**. Letters A–C mark pinned tabs. The green bracket measures the full width of tab A, including its overlap with its neighbor.

![At 72 DIP the first regular tab starts at 204 DIP. At 40 DIP it starts at 108 DIP, moving 96 DIP to the left.](docs/pinned-tab-settings.svg)

| Width per pinned tab | First regular tab, from window left | Space gained with three pinned tabs |
| ---: | ---: | ---: |
| 72 DIP (default) | 204 DIP | 0 DIP |
| 52 DIP | 144 DIP | 60 DIP |
| 40 DIP | 108 DIP | 96 DIP |
| 32 DIP | 84 DIP | 120 DIP |

The diagram uses measurements from Edge at 200% scaling with three horizontal, non-split pinned tabs and one regular tab. Vertical and split tabs, icon size, padding, and the sizes of the new-tab (+), workspace, vertical-tab toggle and window-control buttons are outside the scope of this version. [Measurement records and captures (Korean)](docs/test-results.md)

### Minimum drag area width (`minimumDragAreaWidth`)

In Windhawk's **Settings**, set **Minimum drag area width (DIP)** to **100**, save and restart Edge. The strip reserves at least the requested width between the tabs and the window controls. A smaller request keeps any wider native handle. The default **0** uses Edge's native layout. Values outside 0–100 also use the native layout.

With 28 tabs open at 200% scaling, the draggable area measured 100 DIP at both 825 and 690 DIP window widths. Dragging 99 DIP into the area moved the window at both sizes. [Normal-launch measurements](docs/test-results.md#024-minimum-drag-area-width)

## Install and apply

1. In Windhawk, create a local mod, replace its source with [edge-top-frame-customizer.wh.cpp](edge-top-frame-customizer.wh.cpp), then compile it with **Ctrl+B** and enable it. The local mod ID is `local@edge-top-frame-customizer`.
2. To compare positions, start at 72 DIP with three pinned tabs followed by one regular tab. Note the regular tab's starting position. In the mod's **Settings**, select the **Pinned tab width (DIP)** you want and save.
3. Save your work in open tabs. When ready, enter `edge://restart` in Edge's address bar. Compare at the same window size. If the initial layout still shows 72 DIP, resize the window once and return it to its previous size. [Microsoft's Edge restart instructions](https://learn.microsoft.com/en-us/ecdn/how-to/disable-mdns)

**Upgrading from 0.2.2.** Your saved width takes effect on the next Edge restart, even if you previously enabled diagnostic mode. To keep the native layout, select **72 DIP** before restarting.

### Optional Windows settings window

To adjust pinned tabs with the local mod installed, run the following from the repository directory in Windows PowerShell. The helper uses English by default and Korean on systems with a Korean display language.

```powershell
powershell.exe -NoProfile -STA -File .\settings.ps1
```

**Apply** saves the selected width. **Restore 72 DIP** saves the native width. Both buttons show the restart and verification instructions after saving. Windows may request administrator approval to write the mod settings. The mod accepts valid integer settings from version 0.2.1 and falls back to 72 DIP for a malformed or out-of-range saved value. [Settings helper](settings.ps1)

## Engineering records

- [Build compatibility and verification procedure](docs/compatibility.md)
- [Builds, acceptance tests and measured tab positions (Korean)](docs/test-results.md)
- [Edge binary, symbol and ABI investigation (Korean)](docs/symbol-investigation.md)
