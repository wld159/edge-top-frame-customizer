# Horizontal tab strip height in Edge 158

The independent tab strip height setting remains open. Edge's built-in Touch mode increased the row from **41 to 47 DIP**, while also increasing the address toolbar from **40 to 52 DIP**. The existing Windhawk width hook and the strip's Windows accessibility provider exposed no control for setting just the row height.

## Row height and vertical alignment

On December 2, 2026, Edge 158.0.4370.45 x64 displayed one regular tab with a solid magenta favicon served by a local fixture. Every measurement used a restored 1680 × 1050 px window at 192 DPI (2 px per DIP). A fresh profile supplied the default measurement. In a second isolated profile, Edge Settings showed Touch mode changing from Auto to On. The next browser process showed On before the test selected Off. Measurements followed each change after returning to the fixture.

| Measurement in DIP | Default | Touch on | Touch off |
| --- | ---: | ---: | ---: |
| Strip top from window top | 0 | 7 | 0 |
| Horizontal strip height | 41 | 47 | 41 |
| Active tab height | 41 | 47 | 41 |
| Strip midpoint from strip top | 20.5 | 23.5 | 20.5 |
| Painted favicon center from strip top | 20 | 23 | 20 |
| Close button center from strip top | 20 | 23 | 20 |
| Painted close glyph center from strip top | 20 | 23 | 20 |
| Close button bounds (width × height) | 16 × 16 | 40 × 40 | 16 × 16 |
| Address toolbar top from window top | 40 | 53 | 40 |
| Address toolbar height | 40 | 52 | 40 |

Windows UI Automation supplied the strip, active tab, close button and address toolbar rectangles. The two captions below label unscaled crops from the fixture window. In the Off capture, the favicon occupied window-relative pixel rows [24, 56) and the painted × occupied [32, 48). In the On capture, the intervals were [44, 76) and [52, 68). Both glyphs shared a center one physical pixel above the strip midpoint in each layout.

![Edge Touch mode off and on at the same scale. The magenta favicon and close glyph align in both layouts, and the address toolbar also grows when touch mode is on.](tab-strip-height-comparison.png)

A separate launch with Chromium's touch-layout switch disabled produced the default geometry. With the switch enabled, Edge exited before displaying the fixture. The On column records the effect of selecting On in Edge Settings in the running fixture window. The shared desktop lock covered each live test through cleanup. [Chromium touch layout switch](https://chromium.googlesource.com/chromium/src/+/master/ui/base/ui_base_switches.h)

## Why the setting remains open

- **Existing mod.** The four fields returned by `TabSizes` are pinned, minimum active, minimum inactive and standard widths. The baseline source compiled and linked with the Windhawk 1.7.3 x64 toolchain. [Mod source](../edge-top-frame-customizer.wh.cpp)
- **Windows UI Automation.** The active tab and its enclosing tab lists, including the horizontal strip, reported zero native window handles and lacked the Transform pattern. Only the top-level window in their ancestry exposed Resize. [Microsoft UI Automation resize API](https://learn.microsoft.com/en-us/dotnet/api/system.windows.automation.transformpattern.resize)
- **Layout ownership.** In the repository's Chromium reference, slot layout reads the style's standard height. That height includes strip padding. The frame uses the strip's lower edge and the toolbar overlap when laying out the toolbar. These sources identify the geometry that an Edge implementation must coordinate. [Slot geometry](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout.cc#154) · [Strip height and padding](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/layout_constants.cc#112) · [Frame and toolbar placement](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/frame/layout/browser_view_tabbed_layout_impl.cc#883)

Acceptance requires a PDB-free input for the horizontal row that the mod can apply to a normally launched Edge process. At a second selected height, verify the row and toolbar boundary, both glyph centers, and the toolbar's own height. Restoring the native setting should recover the baseline geometry.
