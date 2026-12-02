# Compatibility

Version 0.2.2 was tested on **Windows 11 x64 with Microsoft Edge 158.0.4370.45 and Windhawk 1.7.3**. The mod checks the Edge DLL's size, PE identifiers and full SHA-256, then verifies the loaded size function and its virtual method table. A different binary, even with the same version number, falls outside the supported build. [Build identification and ABI checks (Korean)](symbol-investigation.md#실제-후크의-abi와-적용-조건)

## Supported part of the Edge window

| Area | What Microsoft documents | What this mod supports |
| --- | --- | --- |
| Platform | Windows 11 is a supported Edge operating system. [Microsoft Learn](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-supported-operating-systems) | The verified Windows x64 build listed above. |
| Pinned tabs | Pin an open tab from its context menu. Edge supports a horizontal strip at the top and vertical tabs at the side. [Pin a tab](https://www.microsoft.com/edge/features/tab-groups?form=MA13FJ) · [Vertical tabs policy](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies/verticaltabsallowed) | The width setting applies to pinned tabs in the top horizontal strip. Regular tabs and vertical tabs keep their native widths. |
| Split screen | Edge can display two pages side by side in one tab. [Split screen policy](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies/splitscreenenabled) | Tabs participating in a split keep their native widths. |
| Width | The cited feature and policy documents do not specify pinned-tab widths in DIP. [Edge policy reference](https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies) | The mod offers 32–72 DIP in steps of 1. The measured native width was 72 DIP. Version 0.2.2 was measured at 32, 51, 52 and 72 DIP with three pinned tabs and one regular tab at 200% scaling. At 32 DIP, adjacent icons overlap slightly. [Measurements (Korean)](test-results.md#022-너비-설정과-복원) |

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
3. Compare horizontal pinned tabs with regular, vertical and split tabs in diagnostic mode. Confirm the DIP units, browser-process scope and module availability during startup.
4. In the same profile, compare the native layout, 40 DIP, 32 DIP and the layout after disabling the mod and restarting. Record the acceptance tests before adding the build to the supported set. [Acceptance results (Korean)](test-results.md#021-명세-인수-시험)

The investigation records the verified binary identifiers and symbol search results used for the current build. [Investigation notes (Korean)](symbol-investigation.md)
