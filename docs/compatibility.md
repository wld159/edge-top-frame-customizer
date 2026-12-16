# Compatibility

## 0.4.0 compatibility checks

The mod runs in the x64 Edge browser process. It checks the file attached to the loaded module once and shares the result between layout hooks and Touch mode. A full version match requires the recorded file size, PE timestamp, image size and SHA-256. Every build must pass the local Windows signature check with the Microsoft Corporation publisher and Microsoft Code Signing PCA 2024 issuer. A signing-chain change requires review. No symbol or pattern download is needed.

| Edge x64 | Policy | Evidence |
| --- | --- | --- |
| `158.0.4370.45` | Legacy exact build | Original [0.2.x measurements](test-results.md) and [Workspace tests](workspaces-windhawk.md). The original DLL was unavailable for the 0.4.0 rerun. |
| `158.0.4370.61` | Same-family patch | All four static checks passed. |
| `159.0.4378.0` (Dev) | Same-family build | All four static checks passed. |
| `159.0.4393.0` (Dev) | Same-family build | All four static checks passed. |
| `159.0.4402.55` | Exact build | All four static checks passed. |
| Other `158.0.4370.x` or `159.0.4402.x` | Same-family patch | Each requested feature needs a unique structural match. No other patch was tested. |
| Other `159.0.x.x` | Same-family build | Check each feature independently, even when the third version number changes. |
| Other version families | Unsupported | Leave the browser at its native settings. |

A known version with mismatched file identifiers is blocked before any feature checks. The inspector reports `same-family-patch` for a new patch of a registered build series and `same-family-build` for another 159.0 series. The latter policy does not extend to 159.1 or 160.

The scanner uses x64 unwind records, class metadata and virtual method tables. In a pattern, `?` spans one four-byte relative displacement. The two Dev builds exposed several differences within 159.0.

- **Pinned tabs** — Both Dev builds call the metrics routine where 4402 uses a tail jump. Both paths require the same four-field calculation and checks for the owner, split state, pin flag and style mode. The alternate storage field differs on 4378. Its offset comes from the validated data accessor.
- **Drag area** — The `FrameGrabHandle` metadata getter moved relative to the size method on 4393. The scanner follows the class metadata table to verify the name.
- **Workspaces** — The 4378 size method tests one state flag. The later variant tests two. Both require the `SpaceworkButton` metadata, child text getter and label setter.
- **Touch mode** — The 4378 handler uses a different local stack slot. Both layouts require a unique handler for the same `browser.touch_mode` key and validated read and write paths.

A disabled feature keeps its saved setting. A missing or ambiguous layout blocks only that feature. Windhawk logs distinguish the shared identity check, individual registration results and deferred application. A registered hook still needs a UI check. Selecting the native Touch mode option leaves the existing Edge preference in place.

### Inspect a local installation

Run in 64-bit PowerShell from the repository root with the Windhawk compiler installed.

```powershell
.\tools\Test-EdgeCompatibility.ps1
.\tools\Test-EdgeCompatibility.ps1 -Json
.\tools\Test-EdgeCompatibility.ps1 -Path 'D:\fixtures\msedge.dll'
```

The script builds a temporary helper and maps each DLL without executing it. `Loaded` means that a running Edge process reported the file path. The report describes the file on disk. `matched` means that the static checks passed, `recheck` identifies a feature requiring investigation, and `blocked` indicates a shared validation failure. The script does not change Edge, Windhawk settings or browser profiles.

### Validation on Windows 11 with Windhawk 1.7.3

The offline tests used two installed DLLs and two DLLs extracted from x64 Edge Dev installers without running them. Both installer signatures were valid and their SHA-256 hashes matched the WinGet manifests for [159.0.4378.0](https://github.com/microsoft/winget-pkgs/blob/master/manifests/m/Microsoft/Edge/Dev/159.0.4378.0/Microsoft.Edge.Dev.installer.yaml) and [159.0.4393.0](https://github.com/microsoft/winget-pkgs/blob/master/manifests/m/Microsoft/Edge/Dev/159.0.4393.0/Microsoft.Edge.Dev.installer.yaml).

Removing one candidate record at a time from a private copy of each DLL's unwind table blocked exactly that feature in all 16 cases. The policy tests also covered invalid signatures, missing hashes, known-version mismatches, unsupported versions and ARM64. A synthetic test rejected simultaneous matches for both size variants. Synthetic hook tests covered horizontal pinned tabs, regular, vertical and split exclusions, alternate storage, drag widths and Korean Workspace labels. The standalone formatter tests cover Unicode graphemes. Settings tests cover integer bounds, default fallback, legacy strings and precedence of integer values. The following command requires the local test sources, which Git ignores. The inspector above works from a clean checkout.

```powershell
$clang = "$env:ProgramFiles\Windhawk\Compiler\bin\clang++.exe"
$test = Join-Path $env:TEMP 'edge-compatibility-test.exe'
& $clang -target x86_64-w64-mingw32 -std=c++23 -O2 -static -municode -DUNICODE -D_UNICODE `
    -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DNTDDI_VERSION=0x0A000008 -D_WIN32_IE=0x0A00 `
    tests/compatibility.cpp -lversion -lwintrust -lcrypt32 -lbcrypt -licu -lcomctl32 -lshell32 -o $test
if ($LASTEXITCODE) { throw 'Build failed' }
# Supply paths to any of the four tested DLLs. Omit paths for synthetic tests only.
& $test "${env:ProgramFiles(x86)}\Microsoft\Edge\Application\159.0.4402.55\msedge.dll"
```

Earlier baseline tests in separate Edge profiles used local fixture pages and the native preference values 2 (Off) and 1 (On). UI Automation measured these **unmodified** layouts on 158.0.4370.61 and 159.0.4402.55 at 100% scaling. The grip was measured separately with 28 tabs.

| Touch mode | Pinned tab | Regular tab | Minimum grip | Tab row | Toolbar |
| --- | ---: | ---: | ---: | ---: | ---: |
| Off | 72 DIP | 256 DIP | 42 DIP | 41 DIP | 40 DIP |
| On | 78 DIP | 256 DIP | 44 DIP | 47 DIP | 52 DIP |

On 159, pinning a tab through its context menu also produced 108/117 px at 150% and 144/156 px at 200% (Off/On). The saved default of 72 leaves both layouts native.

Live verification of the 0.4.0 hooks requires a separate Windhawk registration, which was unavailable during testing. Before release, verify 60 DIP pins and a 15 DIP grip with a real drag, emoji-only display with full tooltip and accessible name, changes to Touch mode and persistence after restart. Repeat the default and boundary settings, combinations, resizing, vertical and split exclusions, delayed loading and restoration after disabling the mod in a disposable profile.

## Historical Edge 158 scope

Versions 0.2.3 through 0.2.7 were tested on **Windows 11 x64 with Microsoft Edge 158.0.4370.45 and Windhawk 1.7.3**. Those versions check the full SHA-256 of the Edge DLL. The width hooks also verify the PE identifiers and their respective size functions and virtual method tables. Touch mode verifies the settings handler's Local State lookup and both integer preference accessors before calling them. A different binary, even with the same version number, falls outside the supported build. [Build identification and ABI checks (Korean)](symbol-investigation.md#실제-후크의-abi와-적용-조건)

## Supported part of the Edge window

| Area | What Microsoft documents | What this mod supports |
| --- | --- | --- |
| Platform | Windows 11 is a supported Edge operating system. [Microsoft Learn](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-supported-operating-systems) | The verified Windows x64 build listed above. |
| Pinned tabs | Pin an open tab from its context menu. Edge supports a horizontal strip at the top and vertical tabs at the side. [Pin a tab](https://www.microsoft.com/edge/features/tab-groups?form=MA13FJ) · [Vertical tabs policy](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies/verticaltabsallowed) | The width setting applies to pinned tabs in the top horizontal strip. Regular tabs and vertical tabs keep their native widths. |
| Split screen | Edge can display two pages side by side in one tab. [Split screen policy](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies/splitscreenenabled) | Tabs participating in a split keep their native widths. |
| Width | The cited feature and policy documents do not specify pinned-tab widths in DIP. [Edge policy reference](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies) | The mod offers 32–72 DIP in steps of 1. The measured native width was 72 DIP. Version 0.2.3 was measured at 32, 40, 52 and 72 DIP with three pinned tabs and one regular tab at 200% scaling. At 32 DIP, adjacent icons overlap slightly. [0.2.3 measurements](test-results.md#023-width-only-settings) |

## Chromium 158 layout scope

The upstream reference is Chromium **158.0.8127.88**, commit `0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e`. Edge 158.0.4370.45 has its own UI implementation. The build and behavior checks above establish support for the Edge binary. [Chromium version](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/VERSION)

In the slot-based layout, `CalculateIdealBounds()` collects each slot's state and size information. For an open pinned slot, `TabWidthConstraints` uses the pinned width for its minimum, crossover and preferred widths. A closed or collapsed slot uses the overlap width. Regular slots can vary with the available space. `CalculateTabBounds()` reads the height separately from the style and advances x by the slot width minus the tab overlap. The available strip width is an input. Chromium 158 also contains a horizontal pinned-tab container that arranges its children using their preferred sizes. Matching coordinates alone cannot identify which function ran in Edge. [Slot state](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout_helper.cc#243) · [Width constraints](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_width_constraints.cc#14) · [Bounds calculation](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout.cc#139) · [Horizontal pinned container](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/common/pinned_tab_container_view_horizontal_layout.cc#53)

| Setting or region | Scope on the verified Edge build |
| --- | --- |
| Horizontal, non-split pinned tab width | Supported from 32 to 72 DIP in steps of 1. Chromium takes the width from the style. Its layout test supplies 64 DIP with an 18-DIP overlap. Edge measured 72 DIP natively and a 17-DIP overlap. [Upstream style](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/tabs/tab_style.cc#49) · [Upstream test inputs](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout_unittest.cc#63) |
| Regular and split tabs | Regular tabs can move when pinned tabs shrink. The mod leaves their own width constraints to Edge. The upstream test covers pinned split tabs, but the Edge mod explicitly excludes split views. Earlier Edge tests compared non-split pins and ordinary split views. They did not construct a pinned split pair. [Upstream split test](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout_unittest.cc#186) · [Edge acceptance tests (Korean)](test-results.md#021-명세-인수-시험) |
| Tab strip height and overall width | Version 0.2.6 uses Edge Touch mode for the two native heights. It updates the native browser preference on Edge's UI thread. The setting applies independently of Edge's display language. Overall width is supplied by the parent layout. [Windhawk settings and measurements](tab-strip-height.md) · [Height and padding](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/layout_constants.cc#112) · [Available width](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout.h#52) |
| New-tab button and window drag space | The new-tab button keeps its native width. Version 0.2.5 offers 10–100 DIP for the horizontal grab handle, with a default of 42 DIP. All three tested widths (10, 42 and 100 DIP) allowed the window to move at both 825 and 690 DIP. [Edge measurements](test-results.md#025-drag-width-and-restore) · [New-tab button](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/frame/horizontal_tab_strip_region_view.cc#744) · [Drag hit testing](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/frame/horizontal_tab_strip_region_view.cc#784) |
| Workspaces and vertical-tab switch buttons | Version 0.2.7 added [Workspace label shortening](workspaces-windhawk.md). The vertical-tab switch button keeps its native size. Microsoft documents access to Workspaces through the top-left menu and a named button in a workspace window. Its visible position does not establish an Edge sizing function or show that the two controls share one. [Microsoft Edge Workspaces](https://support.microsoft.com/en-us/edge/getting-started-with-microsoft-edge-workspaces) |
| Collapsed vertical pane width and tab row height | Outside current support. Chromium has separate sizing for the collapsed pane and for pinned and regular rows. The Edge mod requires horizontal mode. [Pane width](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/frame/vertical_tab_strip_region_view.cc#434) · [Vertical row height](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/common/tab_view_vertical_layout.cc#48) |
| Minimize, maximize/restore and close buttons | Outside current support. Upstream Windows caption buttons have their own preferred size and hit testing. The maximize hit target also participates in Windows 11 Snap Layouts. [Button size](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/frame/windows_caption_button.cc#55) · [Caption hit testing](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/frame/browser_caption_button_container_win.cc#93) |

On the installed 0.2.3 mod, a fresh isolated Edge window with three pinned tabs and one regular tab initially used the native 72 DIP at 200% scaling. After resizing and restoring the window, all three pins measured 52 DIP. The first regular tab moved from x = 204 to x = 144 DIP and remained 256 DIP wide. The 60-DIP shift equals three times the 20-DIP reduction. The 0.2.3 measurements cover 32, 40, 52 and 72 DIP. The full 41-value range is selectable. At 32 DIP the icon centers are 15 DIP apart, so adjacent 16-DIP icons overlap slightly. Other scale factors, touch layouts and edge-of-tab hit targets remain unverified. [0.2.3 measurements](test-results.md#023-width-only-settings) · [Interaction and DPI coverage (Korean)](test-results.md#021-명세-인수-시험)

## Recheck symbols for the verified build

The following PowerShell example uses CDB from the installed WinDbg package to inspect the DLL on disk. The symbol cache is under the temporary directory.

```powershell
$edgeDll = "${env:ProgramFiles(x86)}\Microsoft\Edge\Application\158.0.4370.45\msedge.dll"
$cdb = Join-Path (Get-AppxPackage Microsoft.WinDbg).InstallLocation 'amd64\cdb.exe'
$cache = Join-Path $env:TEMP 'edge-width-symbols'
New-Item -ItemType Directory -Force -Path $cache | Out-Null
& $cdb -sins -y "srv*$cache*https://msdl.microsoft.com/download/symbols" -z $edgeDll -c '!sym noisy; .reload /f msedge.dll; lmv m msedge; x msedge!*GetPinnedWidth*; q'
```

An export-only result with zero matching symbols leaves the function identity unresolved. If a PDB becomes available, compare the GUID and age in the DLL debug directory with the PDB summary. A matching name still needs a caller and layout-context check.

## Verifying a new Edge build

1. Record the version shown by `edge://version` in an isolated profile and the DLL actually loaded. Capture its file version, architecture, signature, SHA-256 and PDB GUID and age.
2. Validate the function against its caller and the resulting tab rectangles. Check parameters, return convention, inlining and whether the measured width reaches the final layout.
3. Record the native layout at 72 DIP, then verify that a narrower width affects only horizontal, non-split pinned tabs. Confirm the DIP units, browser-process scope and module availability during startup.
4. In the same profile, compare the native layout, 40 DIP, 32 DIP and the layout after disabling the mod and restarting. Record the acceptance tests before adding the build to the supported set. [Acceptance results (Korean)](test-results.md#021-명세-인수-시험)

The investigation records the verified binary identifiers and symbol search results for 158.0.4370.45. [Investigation notes (Korean)](symbol-investigation.md)
