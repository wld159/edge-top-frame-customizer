<#
.SYNOPSIS
Measures the horizontal caption space of a crowded Edge test window and drags it.
.DESCRIPTION
Run on the interactive desktop with a restored window in a separate profile.
Open at least 20 tabs with the page title "Drag-area layout fixture".
The test moves the mouse to the far side of the requested space, drags the
window down and right, and releases the mouse. Repeat after resizing the window.
Use the same DPI and tab fixture for the native and configured runs.
Pass -TouchMode On or Off to verify the exact crowded-strip grip width and
the tab row and address toolbar heights for that mode on Edge 158.0.4370.45.
.EXAMPLE
$fixtureProfile = Join-Path $env:TEMP ("edge-drag-test-" + [guid]::NewGuid().ToString("N"))
$null = New-Item -ItemType Directory -Path $fixtureProfile
$page = Join-Path $fixtureProfile 'fixture.html'
Set-Content -LiteralPath $page -Value '<title>Drag-area layout fixture</title>' -Encoding UTF8
$uri = ([uri]$page).AbsoluteUri
$tabs = 1..28 | ForEach-Object { "${uri}?t=$_" }
$exe = Join-Path ${env:ProgramFiles(x86)} 'Microsoft\Edge\Application\msedge.exe'
$fixture = Start-Process $exe -PassThru -ArgumentList (@("--user-data-dir=`"$fixtureProfile`"", '--no-first-run', '--no-default-browser-check') + $tabs)
# Once the tabs are visible, restore the window and narrow it until the tabs fill the strip.
.\Measure-EdgeDragArea.ps1 -BrowserProcessId $fixture.Id -MinimumWidthDip 100
#>
param(
    [Parameter(Mandatory)][int]$BrowserProcessId,
    [Parameter(Mandatory)][ValidateRange(1, 512)][int]$MinimumWidthDip,
    [ValidateSet('Off', 'On')][string]$TouchMode
)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes
Add-Type @'
using System;
using System.Runtime.InteropServices;

public static class DragAreaInput {
    [StructLayout(LayoutKind.Sequential)] public struct Point { public int X, Y; }
    [StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; }
    [DllImport("user32.dll")] public static extern IntPtr SetThreadDpiAwarenessContext(IntPtr context);
    [DllImport("user32.dll")] public static extern uint GetDpiForWindow(IntPtr window);
    [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr window, out Rect rect);
    [DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
    [DllImport("user32.dll")] public static extern bool GetCursorPos(out Point point);
    [DllImport("user32.dll")] public static extern IntPtr WindowFromPoint(Point point);
    [DllImport("user32.dll")] public static extern IntPtr GetAncestor(IntPtr window, uint flags);
    [DllImport("user32.dll")] public static extern short GetAsyncKeyState(int key);
    [DllImport("user32.dll")] public static extern bool IsZoomed(IntPtr window);
    [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr window);
    [DllImport("user32.dll")] public static extern void mouse_event(uint flags, uint x, uint y, uint data, UIntPtr extra);
    [DllImport("user32.dll")] public static extern IntPtr SendMessageTimeout(IntPtr window, uint msg, IntPtr wparam, IntPtr lparam, uint flags, uint timeout, out IntPtr result);
}
'@

function Read-WindowRect {
    $r = New-Object DragAreaInput+Rect
    if (![DragAreaInput]::GetWindowRect($hwnd, [ref]$r)) { throw 'Window disappeared.' }
    return $r
}

function Read-HitTest([int]$x, [int]$y) {
    $result = [IntPtr]::Zero
    $coords = (($y -band 0xffff) -shl 16) -bor ($x -band 0xffff)
    if (![DragAreaInput]::SendMessageTimeout($hwnd, 0x84, [IntPtr]::Zero, [IntPtr]$coords, 2, 1000, [ref]$result)) {
        throw 'Edge did not respond to WM_NCHITTEST.'
    }
    return $result.ToInt32()
}

$browser = Get-Process -Id $BrowserProcessId
$hwnd = $browser.MainWindowHandle
if ($browser.ProcessName -ne 'msedge' -or !$hwnd -or [DragAreaInput]::IsZoomed($hwnd)) {
    throw 'Specify the main browser process of a restored Edge test window.'
}
$commandLine = (Get-CimInstance Win32_Process -Filter "ProcessId = $BrowserProcessId").CommandLine
if ($commandLine -notmatch '--user-data-dir=' -or $commandLine -match '--(?:remote-debugging|enable-ui-devtools)') {
    throw 'Use a separate test profile and a normal launch without a debugging endpoint.'
}

$oldContext = [DragAreaInput]::SetThreadDpiAwarenessContext([IntPtr](-4))
try {
    $root = [Windows.Automation.AutomationElement]::FromHandle($hwnd)
    $class = [Windows.Automation.AutomationElement]::ClassNameProperty
    $descendants = [Windows.Automation.TreeScope]::Descendants
    $handleCondition = New-Object Windows.Automation.PropertyCondition($class, 'FrameGrabHandle')
    $handle = $root.FindFirst($descendants, $handleCondition)
    $tabCondition = New-Object Windows.Automation.PropertyCondition($class, 'EdgeTab')
    $tabs = $root.FindAll($descendants, $tabCondition)
    $fixtureTabs = @($tabs | Where-Object { $_.Current.Name -like '*Drag-area layout fixture*' })
    if (!$handle -or $fixtureTabs.Count -lt 20) {
        throw "Expected a horizontal test window with at least 20 fixture tabs, found $($fixtureTabs.Count)."
    }
    $bounds = $handle.Current.BoundingRectangle
    if ($bounds.IsEmpty -or $bounds.Width -le 0) { throw 'The horizontal drag handle is hidden.' }
    $scale = [DragAreaInput]::GetDpiForWindow($hwnd) / 96.0
    $tabWidthDip = $fixtureTabs[0].Current.BoundingRectangle.Width / $scale
    if ($tabWidthDip -le 0 -or $tabWidthDip -ge 256) { throw 'The fixture tabs have not filled the strip.' }
    $row = [int][Math]::Floor($bounds.Top + $bounds.Height / 2)
    $mid = [int][Math]::Floor($bounds.Left + $bounds.Width / 2)
    if ((Read-HitTest $mid $row) -ne 2) { throw 'The middle of the reported handle does not hit the window caption.' }
    # Extend from the visible handle through any adjoining native caption space.
    $start = $mid
    $end = $mid + 1
    $rect = Read-WindowRect
    while ($start -gt $rect.Left -and (Read-HitTest ($start - 1) $row) -eq 2) { $start-- }
    while ($end -lt $rect.Right -and (Read-HitTest $end $row) -eq 2) { $end++ }
    $captionDip = ($end - $start) / $scale
    if ($TouchMode) {
        $expectedGrip = if ($TouchMode -eq 'On' -and $MinimumWidthDip -eq 42) { 44 } else { $MinimumWidthDip }
        $expectedRow = if ($TouchMode -eq 'On') { 47 } else { 41 }
        $expectedToolbar = if ($TouchMode -eq 'On') { 52 } else { 40 }
        $toolbarType = New-Object Windows.Automation.PropertyCondition([Windows.Automation.AutomationElement]::ControlTypeProperty, [Windows.Automation.ControlType]::ToolBar)
        $toolbar = $root.FindFirst($descendants, $toolbarType)
        if (!$toolbar) { throw 'The address toolbar is missing.' }
        $rowDip = $fixtureTabs[0].Current.BoundingRectangle.Height / $scale
        $toolbarDip = $toolbar.Current.BoundingRectangle.Height / $scale
        if ($bounds.Width / $scale -ne $expectedGrip -or $captionDip -ne $expectedGrip -or
            $rowDip -ne $expectedRow -or $toolbarDip -ne $expectedToolbar) {
            throw "Touch $TouchMode with $MinimumWidthDip DIP selected: handle $($bounds.Width / $scale), caption $captionDip, tab row $rowDip, toolbar $toolbarDip DIP."
        }
    }
    # Exercise the far end of the requested region, including any new space.
    $dragX = [int][Math]::Min($end - 2, $start + [Math]::Ceiling($MinimumWidthDip * $scale) - 2)
    $dragX = [Math]::Max($start, $dragX)

    [void][DragAreaInput]::SetForegroundWindow($hwnd)
    Start-Sleep -Milliseconds 150
    if ([DragAreaInput]::GetForegroundWindow() -ne $hwnd -or [DragAreaInput]::GetAsyncKeyState(1) -lt 0) {
        throw 'The fixture must be in the foreground with the left mouse button released.'
    }
    $original = New-Object DragAreaInput+Point
    if (![DragAreaInput]::GetCursorPos([ref]$original)) { throw 'Cannot read the cursor position.' }
    $point = New-Object DragAreaInput+Point
    $point.X = $dragX
    $point.Y = $row
    if ([DragAreaInput]::GetAncestor([DragAreaInput]::WindowFromPoint($point), 2) -ne $hwnd) {
        throw 'Another window covers the drag point.'
    }

    $down = $false
    try {
        if (![DragAreaInput]::SetCursorPos($dragX, $row)) { throw 'Cannot position the pointer on the test window.' }
        [DragAreaInput]::mouse_event(2, 0, 0, 0, [UIntPtr]::Zero)
        $down = $true
        foreach ($step in 1..8) {
            Start-Sleep -Milliseconds 40
            if (![DragAreaInput]::SetCursorPos(($dragX + 8 * $step), ($row + 4 * $step))) { throw 'Cannot move the pointer.' }
        }
        Start-Sleep -Milliseconds 100
    } finally {
        if ($down) { [DragAreaInput]::mouse_event(4, 0, 0, 0, [UIntPtr]::Zero) }
        [void][DragAreaInput]::SetCursorPos($original.X, $original.Y)
    }
    Start-Sleep -Milliseconds 300
    $moved = Read-WindowRect
    $dx = $moved.Left - $rect.Left
    $dy = $moved.Top - $rect.Top
    $sizePreserved = ($moved.Right - $moved.Left) -eq ($rect.Right - $rect.Left) -and
        ($moved.Bottom - $moved.Top) -eq ($rect.Bottom - $rect.Top)
    $result = [pscustomobject]@{
        FixtureTabs = $fixtureTabs.Count; FirstTabWidthDip = $tabWidthDip
        WindowWidthDip = ($rect.Right - $rect.Left) / $scale
        HandleDip = $bounds.Width / $scale; CaptionDip = $captionDip
        DragOffsetDip = ($dragX - $start) / $scale; ExpectedMinimumDip = $MinimumWidthDip; MoveXpx = $dx; MoveYpx = $dy
        SizePreserved = $sizePreserved
    }
    if ($TouchMode) {
        $result | Add-Member -NotePropertyMembers @{TouchMode = $TouchMode; TabRowDip = $rowDip; AddressToolbarDip = $toolbarDip}
    }
    $result
    # Windows consumes the first few pixels crossing the system drag threshold.
    if ($dx -lt 32 -or $dx -gt 64 -or $dy -lt 16 -or $dy -gt 32 -or !$sizePreserved) {
        throw "Unexpected window drag: movement ($dx, $dy) px, size preserved $sizePreserved."
    }
    if ($captionDip -lt $MinimumWidthDip) { throw "Draggable width $captionDip DIP is below $MinimumWidthDip DIP." }
} finally {
    if ($oldContext -ne [IntPtr]::Zero) { [void][DragAreaInput]::SetThreadDpiAwarenessContext($oldContext) }
}
