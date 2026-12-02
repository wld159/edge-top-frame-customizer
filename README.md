# Edge Top Frame Customizer

Adjust the width of pinned tabs in Microsoft Edge's top horizontal tab strip. Version **0.2.2** supports **Windows 11 x64, Edge 158.0.4370.45** (verified binary), and **Windhawk 1.7.3**. Choose **32–72 DIP** in 1-DIP steps. A DIP is a device-independent pixel. [Compatibility and Microsoft references](docs/compatibility.md)

## Which part of Edge changes?

The capture below shows three pinned tabs (globe icons) between the tab menu on the left and the regular tab labeled `WIDTH-NORMAL`. The width setting changes the horizontal layout bounds of each of those three pinned tabs. The regular tab moves left as the pinned tabs take up less space.

![Edge tab strip at native width showing the tab menu, three pinned globe icons and the regular tab labeled WIDTH-NORMAL.](docs/baseline-tab-strip.png)

### Pinned tab width (`pinnedTabWidth`)

Choose an integer from **32 to 72**. **72 DIP** is the default and the measured native width on this build. Turn **Diagnostic only** off to apply a smaller width. At **40 DIP**, each pinned tab uses 32 DIP less. With three pinned tabs, the first regular tab moves **96 DIP left** and keeps its measured width of 256 DIP. At the minimum of 32 DIP, adjacent 16-DIP icons overlap slightly in the tested layout.

### Diagnostic only (`diagnosticOnly`)

This switch defaults to **on**. It keeps the native tab layout and logs the first eligible horizontal pinned tab when Windhawk logging is enabled. Turn it **off** to use the saved width. The diagram holds the saved width at **40 DIP** to show the effect of the switch. Letters A–C mark pinned tabs. The green bracket measures the full width of tab A, including its overlap with its neighbor.

![With a saved width of 40 DIP and Diagnostic only on, pinned tabs use 72 DIP and the regular tab starts at 204 DIP. With the switch off, they use 40 DIP and the regular tab starts at 108 DIP.](docs/pinned-tab-settings.svg)

| Example with three pinned tabs | Saved width | Diagnostic only | Width per pinned tab | First regular tab, from window left |
| --- | ---: | --- | ---: | ---: |
| Check the native layout | 40 DIP | On | 72 DIP | 204 DIP |
| Apply a narrower width | 40 DIP | Off | 40 DIP | 108 DIP |
| Use a less compact layout | 52 DIP | Off | 52 DIP | 144 DIP |
| Restore the default | 72 DIP | Off | 72 DIP | 204 DIP |

The diagram uses measurements from Edge at 200% scaling with three horizontal, non-split pinned tabs and one regular tab. The mod changes tab width only. Vertical and split tabs, icon size, padding, and the sizes of the new-tab (+), workspace, vertical-tab toggle and window-control buttons are outside the scope of this version. [Measurement records and captures (Korean)](docs/test-results.md)

## Install and apply

1. In Windhawk, create a local mod, replace its source with [edge-top-frame-customizer.wh.cpp](edge-top-frame-customizer.wh.cpp), then compile it with **Ctrl+B** and enable it. The local mod ID is `local@edge-top-frame-customizer`.
2. To compare positions, start at 72 DIP with three pinned tabs followed by one regular tab. Note the regular tab's starting position. In the mod's **Settings**, select the **Pinned tab width (DIP)** you want, turn **Diagnostic only** off, and save.
3. Save your work in open tabs. When ready, enter `edge://restart` in Edge's address bar. Compare at the same window size. If the initial layout still shows 72 DIP, resize the window once and return it to its previous size. [Microsoft's Edge restart instructions](https://learn.microsoft.com/en-us/ecdn/how-to/disable-mdns)

### Optional Windows settings window

With the local mod installed, run the following from the repository directory in Windows PowerShell. The helper uses English by default and Korean on systems with a Korean display language.

```powershell
powershell.exe -NoProfile -STA -File .\settings.ps1
```

**Apply** saves the selected width. **Restore 72 DIP** saves the native width. Both buttons show the restart and verification instructions after saving. Use Windhawk to change **Diagnostic only**. Windows may request administrator approval to write the mod settings. The mod accepts valid integer settings from version 0.2.1 and falls back to 72 DIP for a malformed or out-of-range saved value. [Settings helper](settings.ps1)

## Engineering records

- [Build compatibility and verification procedure](docs/compatibility.md)
- [Builds, acceptance tests and measured tab positions (Korean)](docs/test-results.md)
- [Edge binary, symbol and ABI investigation (Korean)](docs/symbol-investigation.md)
