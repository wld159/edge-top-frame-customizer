# Workspaces name characters in Windhawk 0.2.7

The **Workspaces name characters** setting defaults to **Use Edge's label**. After saving a setting and restarting Edge, 0 shows the workspace emoji alone. A positive setting adds a space and up to that many user-perceived characters from the start of the name. The mod changes the button's child label. The parent continues to provide the full hover tooltip and accessible name.

## Measurements

The test used Edge 158.0.4370.45 x64, Windhawk 1.7.3, and the DLL built from the 0.2.7 [distribution source](../edge-top-frame-customizer.wh.cpp). Edge saved `qA Lighthouse Project` in a separate setup run and exited. Each measurement used a fresh ordinary launch on a copy of that saved profile and reopened the same workspace from the Workspaces menu. The test checked the workspace ID and original name before and after each run. There was no save or rename action during measurement.

A separate temporary Windhawk registration supplied each setting to the same compiled DLL. Process module enumeration confirmed the matching DLL loaded in each browser. No PDB, debugger, or native UI inspector was used in the acceptance run. Each capture shows the entire button at 96 DPI.

| Workspaces setting | Actual button | Button width (DIP) | First-tab x (DIP) |
| --- | --- | ---: | ---: |
| Use Edge's label | ![Full workspace title](workspaces-v027-baseline.png) | 153 | 197 |
| 0 | ![Emoji only](workspaces-v027-limit-0.png) | 33 | 77 |
| 1 | ![Emoji and lowercase q](workspaces-v027-limit-1.png) | 43 | 87 |
| 2 | ![Emoji followed by lowercase q and uppercase A](workspaces-v027-limit-2.png) | 51 | 95 |

In all four runs, a real mouse hover opened the tooltip `qA Lighthouse Project`. Windows UI Automation read the accessible name as `📽️ qA Lighthouse Project`. The first tab moved left by the same amount as the button width decreased.

The acceptance run covered reopening from the menu with a separate registration per value. An earlier trial opened the workspace directly by command-line ID and reused one temporary registration across settings. It retained the native label on the first 0 run. That test did not isolate which of those two differences caused the result. Rename behavior remains open in [issue #3](https://github.com/wld159/edge-top-frame-customizer/issues/3).

The [standalone tests](../tests/workspace-button-label.cpp) use the formatter and setting parser from the distribution source. They cover casing, grapheme boundaries, and native fallback for missing or invalid settings.
