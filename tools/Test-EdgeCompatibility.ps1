[CmdletBinding()]
param(
    [string[]] $Path,
    [switch] $Json,
    [string] $Compiler = "$env:ProgramFiles\Windhawk\Compiler\bin\clang++.exe"
)

$ErrorActionPreference = 'Stop'
if (![Environment]::Is64BitProcess) { throw 'Run the inspector in 64-bit PowerShell.' }

$loaded = @{}
foreach ($browser in Get-Process -Name msedge -ErrorAction SilentlyContinue) {
    try {
        foreach ($module in $browser.Modules) {
            if ($module.ModuleName -eq 'msedge.dll') {
                $loaded[$module.FileName] = $true
                break
            }
        }
    } catch {
        Write-Warning "Could not enumerate Edge process $($browser.Id)."
    }
}
if (!$Path) {
    $Path = @(
        foreach ($root in @(${env:ProgramFiles(x86)}, $env:ProgramFiles, $env:LOCALAPPDATA)) {
            Get-ChildItem "$root\Microsoft\Edge\Application\*\msedge.dll" -File -ErrorAction SilentlyContinue |
                Select-Object -ExpandProperty FullName
        }
        $loaded.Keys
    )
}
if (!$Path) { throw 'No Edge DLLs found. Specify -Path to inspect a copy.' }

# Only the short-lived helper is built. Edge and the Windhawk installation are read-only.
$helper = Join-Path ([IO.Path]::GetTempPath()) ("edge-check-" + [guid]::NewGuid() + ".exe")
try {
    $flags = @(
        '-target', 'x86_64-w64-mingw32', '-std=c++23', '-O2', '-static', '-municode',
        '-DUNICODE', '-D_UNICODE', '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00',
        '-DNTDDI_VERSION=0x0A000008', "$PSScriptRoot\inspect-edge.cpp",
        '-lversion', '-lwintrust', '-lcrypt32', '-lbcrypt', '-o', $helper
    )
    & $Compiler @flags
    if ($LASTEXITCODE) { throw "Inspector build failed ($LASTEXITCODE)." }
    $reports = foreach ($dll in ($Path | Sort-Object -Unique)) {
        $full = (Get-Item -LiteralPath $dll).FullName
        $output = & $helper $full
        if ($LASTEXITCODE) { throw "Could not inspect $full ($LASTEXITCODE)." }
        $report = $output | ConvertFrom-Json
        $report | Add-Member NoteProperty Path $full
        $report | Add-Member NoteProperty Loaded $loaded.ContainsKey($full)
        $report
    }
    if ($Json) {
        ConvertTo-Json -InputObject @($reports)
    } else {
        $reports | Format-Table Version, Loaded, Policy, PinnedTabs, DragArea, Workspaces, TouchMode -AutoSize
        $reports | Format-List Path, Machine, MicrosoftSigned, FileSize, TimeDateStamp, SizeOfImage, SHA256
    }
} finally {
    if (Test-Path -LiteralPath $helper) { Remove-Item -LiteralPath $helper }
}
