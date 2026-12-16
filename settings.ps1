#Requires -Version 5.1
[CmdletBinding(DefaultParameterSetName='Pinned')]
param(
    [ValidateRange(32, 72)]
    [Parameter(ParameterSetName='Pinned')]
    [int]$SaveWidth,
    [Parameter(ParameterSetName='Drag')]
    [ValidateRange(10, 100)]
    [int]$SaveDragAreaWidth
)

$ErrorActionPreference = 'Stop'
$modPath = 'SOFTWARE\Windhawk\Engine\Mods\local@edge-top-frame-customizer'
$registry = [Microsoft.Win32.RegistryKey]::OpenBaseKey('LocalMachine', 'Registry64')
$scriptPath = $PSCommandPath
$integerWidthVersions = @('0.3.1', '0.4.0')
$dragVersions = @('0.2.5', '0.2.6', '0.2.7', '0.3.0') + $integerWidthVersions

$useKorean = [Globalization.CultureInfo]::CurrentUICulture.TwoLetterISOLanguageName -eq 'ko'

function Get-Text([string]$english, [string]$korean) {
    if ($useKorean) { return $korean }
    return $english
}

function Get-SavedWidth([switch]$DragArea) {
    $key = $registry.OpenSubKey("$modPath\Settings")
    if (!$key) { throw (Get-Text 'Check that Edge Top Frame Customizer is installed in Windhawk.' 'Windhawk에 Edge 상단 프레임 사용자 지정 Mod가 설치되어 있는지 확인해 주세요.') }
    try {
        $name = if ($DragArea) { 'minimumDragAreaWidth' } else { 'pinnedTabWidth' }
        $value = $key.GetValue($name)
        if ($value -is [string] -and $value -cmatch '\A[1-9][0-9]{1,2}\z') { $value = [int]$value }
        if ($DragArea) {
            if ($value -is [int] -and $value -ge 10 -and $value -le 100) { return $value }
            return 42
        }
        if ($value -is [int] -and $value -ge 32 -and $value -le 72) { return $value }
        return 72
    } finally { $key.Dispose() }
}

function Set-SavedWidth([int]$width, [switch]$DragArea) {
    if ($DragArea) {
        if ($width -lt 10 -or $width -gt 100) { throw (Get-Text 'Choose 10–100 DIP.' '10~100 DIP 중에서 선택해 주세요.') }
    } elseif ($width -lt 32 -or $width -gt 72) { throw (Get-Text 'Choose a width between 32 and 72 DIP.' '32~72 DIP 중에서 선택해 주세요.') }
    $mod = $registry.OpenSubKey($modPath, $true)
    if (!$mod) { throw (Get-Text 'The Windhawk mod could not be found.' 'Windhawk Mod를 찾을 수 없습니다.') }
    try {
        $version = $mod.GetValue('Version')
        if ($DragArea -and $version -notin $dragVersions) { throw (Get-Text 'This mod version does not support drag area settings.' '이 Mod 버전은 드래그 영역 설정을 지원하지 않습니다.') }
        if ($version -notin $dragVersions -and $version -notin @('0.2.3', '0.2.4')) { throw (Get-Text 'Unsupported mod version.' '지원하지 않는 Mod 버전입니다.') }
        $settings = $mod.OpenSubKey('Settings', $true)
        if (!$settings) { throw (Get-Text 'The Windhawk settings could not be found.' 'Windhawk 설정을 찾을 수 없습니다.') }
        $name = if ($DragArea) { 'minimumDragAreaWidth' } else { 'pinnedTabWidth' }
        try {
            if ($version -in $integerWidthVersions) { $settings.SetValue($name, $width, 'DWord') }
            else { $settings.SetValue($name, [string]$width, 'String') }
        } finally { $settings.Dispose() }
        $seconds = [DateTimeOffset]::UtcNow.ToUnixTimeSeconds() -band 0x7fffffff
        $mod.SetValue('SettingsChangeTime', [int]$seconds, 'DWord')
    } finally { $mod.Dispose() }
}

if ($PSBoundParameters.ContainsKey('SaveWidth')) {
    try { Set-SavedWidth $SaveWidth; exit 0 }
    catch { [Console]::Error.WriteLine($_.Exception.Message); exit 1 }
}

if ($PSBoundParameters.ContainsKey('SaveDragAreaWidth')) {
    try { Set-SavedWidth $SaveDragAreaWidth -DragArea; exit 0 }
    catch { [Console]::Error.WriteLine($_.Exception.Message); exit 1 }
}

Add-Type -AssemblyName System.Windows.Forms,System.Drawing
[Windows.Forms.Application]::EnableVisualStyles()
$form = [Windows.Forms.Form]::new()
$form.Text = (Get-Text 'Edge Top Frame Customizer' 'Edge 상단 프레임 사용자 지정')
$form.Font = [Drawing.Font]::new('Malgun Gothic', 10)
$form.AutoScaleMode = 'Font'
$form.AutoSize = $true
$form.AutoSizeMode = 'GrowAndShrink'
$form.FormBorderStyle = 'FixedDialog'
$form.MaximizeBox = $false
$form.MinimizeBox = $false
$form.StartPosition = 'CenterScreen'

$panel = [Windows.Forms.TableLayoutPanel]::new()
$panel.AutoSize = $true
$panel.Padding = [Windows.Forms.Padding]::new(14)
$panel.ColumnCount = 2
$form.Controls.Add($panel)
$label = [Windows.Forms.Label]::new()
$label.Text = (Get-Text 'Horizontal pinned tab width (DIP)' '가로 고정 탭 너비 (DIP)')
$label.Anchor = 'Left'
$label.AutoSize = $true
$panel.Controls.Add($label, 0, 0)
$choice = [Windows.Forms.NumericUpDown]::new()
$choice.Minimum = 32
$choice.Maximum = 72
$choice.Anchor = 'Left, Right'
$panel.Controls.Add($choice, 1, 0)

$save = [Windows.Forms.Button]::new()
$save.Text = (Get-Text 'Apply' '적용')
$save.AutoSize = $true
$restore = [Windows.Forms.Button]::new()
$restore.Text = (Get-Text 'Restore 72 DIP' '72 DIP로 복원')
$restore.AutoSize = $true
$panel.Controls.Add($save, 0, 1)
$panel.Controls.Add($restore, 1, 1)
$form.AcceptButton = $save

$mod = $registry.OpenSubKey($modPath)
$hasDragArea = $false
if ($mod) {
    try { $hasDragArea = $mod.GetValue('Version') -in $dragVersions }
    finally { $mod.Dispose() }
}
if ($hasDragArea) {
    $dragLabel = [Windows.Forms.Label]::new()
    $dragLabel.Text = (Get-Text 'Minimum drag area width (DIP) · Default: 42 DIP' '최소 드래그 영역 너비 (DIP) · 기본값: 42 DIP')
    $dragLabel.AutoSize = $true
    $dragLabel.Anchor = 'Left'
    $dragChoice = [Windows.Forms.NumericUpDown]::new()
    $dragChoice.Minimum = 10
    $dragChoice.Maximum = 100
    $dragChoice.Anchor = 'Left, Right'
    $dragSave = [Windows.Forms.Button]::new()
    $dragSave.Text = (Get-Text 'Apply drag width' '드래그 너비 적용')
    $dragSave.AutoSize = $true
    $dragRestore = [Windows.Forms.Button]::new()
    $dragRestore.Text = (Get-Text 'Restore default (42 DIP)' '기본값으로 복원 (42 DIP)')
    $dragRestore.AutoSize = $true
    $panel.Controls.Add($dragLabel, 0, 2)
    $panel.Controls.Add($dragChoice, 1, 2)
    $panel.Controls.Add($dragSave, 0, 3)
    $panel.Controls.Add($dragRestore, 1, 3)
    $dragChoice.Add_Enter({ $form.AcceptButton = $dragSave })
    $choice.Add_Enter({ $form.AcceptButton = $save })
    $dragSave.Add_Click({ Save-Choice ([int]$dragChoice.Value) -DragArea })
    $dragRestore.Add_Click({ Save-Choice 42 -DragArea })
}

$status = [Windows.Forms.Label]::new()
$status.AutoSize = $true
$status.Margin = [Windows.Forms.Padding]::new(3, 10, 3, 3)
$panel.Controls.Add($status, 0, 4)
$panel.SetColumnSpan($status, 2)

$scope = [Windows.Forms.Label]::new()
$scope.AutoSize = $true
$scope.Text = (Get-Text "Edge x64 · Drag area 10–100 DIP`nHorizontal, non-split pinned tabs · 32–72 DIP" "Edge x64 · 드래그 영역 10~100 DIP`n지원 대상  가로 고정 탭(비분할) · 32~72 DIP")
$panel.Controls.Add($scope, 0, 5)
$panel.SetColumnSpan($scope, 2)

function Save-Choice([int]$width, [switch]$DragArea) {
    try {
        try { Set-SavedWidth $width -DragArea:$DragArea }
        catch [System.UnauthorizedAccessException], [System.Security.SecurityException] {
            $windowsPS = "$env:SystemRoot\System32\WindowsPowerShell\v1.0\powershell.exe"
            $option = if ($DragArea) { '-SaveDragAreaWidth' } else { '-SaveWidth' }
            $arguments = "-NoProfile -File ""$scriptPath"" $option $width"
            $writer = Start-Process $windowsPS -ArgumentList $arguments -Verb RunAs -WindowStyle Hidden -Wait -PassThru
            if ($writer.ExitCode -ne 0) { throw (Get-Text 'The width could not be saved.' '너비를 저장하지 못했습니다.') }
        }
        if ((Get-SavedWidth -DragArea:$DragArea) -ne $width) { throw (Get-Text 'The saved width differs from the selection.' '저장된 너비를 다시 확인해 주세요.') }
        if ($DragArea) {
            $dragChoice.Value = $width
            $status.Text = (Get-Text "Drag area saved at $width DIP · Restart Edge to apply" "드래그 영역 $width DIP 저장됨 · Edge 재시작 필요")
            return
        }
        $choice.Value = $width
        $status.Text = (Get-Text "Saved $width DIP · Restart Edge to apply" "$width DIP 저장됨 · Edge 재시작 필요")
        $expected = if ($width -eq 72) {
            (Get-Text 'Check that the first regular tab returns to its original position at 72 DIP.' '첫 일반 탭이 기본 너비(72 DIP)에서의 원래 위치로 돌아오는지 확인하세요.')
        } else {
            $shift = 3 * (72 - $width)
            (Get-Text "Compared with 72 DIP, the first regular tab should move about $shift DIP to the left." "기본 72 DIP일 때와 비교해 첫 일반 탭이 왼쪽으로 약 $shift DIP 이동하는지 확인하세요.")
        }
        $message = if ($useKorean) {
@"
$width DIP를 저장했습니다. 열어 둔 작업을 저장한 뒤
Edge 주소창에 다음 주소를 입력하고 Enter를 누르세요.
edge://restart

적용 시험
Windhawk에서 Mod가 켜져 있는지 확인하세요.
같은 크기의 가로 창에 고정 탭 3개와 일반 탭 1개를 두세요.
$expected
변화가 보이지 않으면 창의 가로 크기를 한 번 바꿔 보세요.
"@
        } else {
@"
Saved $width DIP. Save any work in your open tabs, then enter
edge://restart in the Edge address bar and press Enter.

Check the result
Make sure the mod is enabled in Windhawk.
Use three pinned tabs followed by one regular tab in a horizontal tab strip.
Compare the tab positions at the same window size.
$expected
If the layout still looks unchanged, resize the window once.
"@
        }
        $title = Get-Text 'Restart Edge and check the result' 'Edge 재시작 및 적용 시험'
        [void][Windows.Forms.MessageBox]::Show($form, $message, $title,
            [Windows.Forms.MessageBoxButtons]::OK, [Windows.Forms.MessageBoxIcon]::Information)
    } catch {
        [void][Windows.Forms.MessageBox]::Show($form, $_.Exception.Message, $form.Text)
    }
}
$save.Add_Click({ Save-Choice ([int]$choice.Value) })
$restore.Add_Click({ Save-Choice 72 })
try {
    if ($hasDragArea) { $dragChoice.Value = Get-SavedWidth -DragArea }
    $choice.Value = Get-SavedWidth
    $status.Text = (Get-Text 'Restart Edge after saving to apply the selected width.' '저장한 너비는 다음 Edge 재시작부터 적용됩니다.')
    [void]$form.ShowDialog()
} catch {
    [void][Windows.Forms.MessageBox]::Show($_.Exception.Message)
} finally {
    $form.Dispose()
    $registry.Dispose()
}
