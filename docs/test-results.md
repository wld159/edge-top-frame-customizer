# 빌드 및 시험 결과

## 0.2.6 Touch mode and drag width

On December 2, 2026, the Windhawk 1.7.3 engine loaded the combined mod in a copy of Edge 158.0.4370.45 x64 on Windows 11. Each drag width was saved before launching a fresh profile with 28 local tabs in a restored 1280-DIP-wide window at 100% scaling. Saving On and Off called Edge's native preference service in the same running process. The original fixture window remained open throughout. The [pointer test](../tests/Measure-EdgeDragArea.ps1) checked the UI Automation bounds and the contiguous Windows caption hit target before dragging near its far end.

| Selected drag width | Touch | Grab handle / caption (DIP) | Tab row / toolbar (DIP) | Drag offset (DIP) | Window movement (px) |
| ---: | --- | ---: | ---: | ---: | ---: |
| 10 DIP | Off | 10 / 10 | 41 / 40 | 8 | +56, +28 |
| 10 DIP | On | 10 / 10 | 47 / 52 | 8 | +56, +28 |
| 42 DIP | Off | 42 / 42 | 41 / 40 | 40 | +56, +28 |
| 42 DIP | On | 44 / 44 | 47 / 52 | 40 | +56, +28 |
| 100 DIP | Off | 100 / 100 | 41 / 40 | 98 | +56, +28 |
| 100 DIP | On | 100 / 100 | 47 / 52 | 98 | +56, +28 |

All six drags moved the window and preserved its size. Before the integration fix, selecting 10 DIP produced a 44-DIP grip with Touch On. Edge uses a 44-DIP native grip in that mode. The combined mod recognizes this native size when applying a custom width. Selecting the default (42) restores Edge's native grip in either mode.

The Korean-language fixture repeated the 10-DIP On and Off cases with the same dimensions and displacement. On a separate start with the disposable profile set to Off and Windhawk preset to On, the tab row measured 47 DIP. Edge saved the value 1 on shutdown. Starting the same profile with Windhawk preset to Off produced a 41-DIP row and saved 2. With **Use Edge's setting** selected, a profile seeded with On kept both its 47-DIP row and its native value of 1.

To repeat a row with the restored fixture in the foreground, set the drag width and restart Edge, save the Touch mode in Windhawk, then run the test with both selections. For example, use `./tests/Measure-EdgeDragArea.ps1 -BrowserProcessId $fixture.Id -MinimumWidthDip 10 -TouchMode On`. The optional mode check verifies exact dimensions for this crowded horizontal layout.

## 0.2.5 drag width and restore

On December 2, 2026, Windhawk 1.7.3 loaded 0.2.5 in an isolated copy of Edge 158.0.4370.45 x64 at 100% scaling. For each setting, a fresh profile opened 28 tabs. The [pointer test](../tests/Measure-EdgeDragArea.ps1) measured the continuous caption hit target and moved the restored window, first at 825 DIP and then at 690 DIP.

| Setting | Window width | Visible fixture tabs in UI Automation | Grab handle / caption target | Drag offset | Window movement (px) |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 10 DIP | 825 DIP | 28 | 10 / 10 DIP | 8 DIP | +56, +28 |
| 10 DIP | 690 DIP | 28 | 10 / 10 DIP | 8 DIP | +56, +28 |
| 42 DIP | 825 DIP | 28 | 42 / 42 DIP | 40 DIP | +48, +24 |
| 42 DIP | 690 DIP | 27 | 42 / 42 DIP | 40 DIP | +56, +28 |
| 100 DIP | 825 DIP | 28 | 100 / 100 DIP | 98 DIP | +56, +28 |
| 100 DIP | 690 DIP | 23 | 100 / 100 DIP | 98 DIP | +56, +28 |

All six drags preserved the window size. The temporary Windhawk registration, DLL, copied browser and profiles were removed after the trial.

In separate English and Korean Windows settings form tests, the width menu offered 10 through 100 DIP in 1-DIP steps and displayed the 42-DIP default. The Apply button saved 100 and 10 in turn. The drag-area restore button then selected and saved 42 while the pinned-tab width stayed at 52. The tests used a temporary registry key. A legacy saved value of 0 opened at 42 DIP.

## 0.2.4 minimum drag area width

On December 2, 2026, Windhawk 1.7.3 loaded the test DLL in a normally launched copy of Edge 158.0.4370.45 x64. Each run opened 28 local tabs in a fresh profile at 200% scaling. The same restored window was resized from 825 to 690 DIP. The [acceptance test](../tests/Measure-EdgeDragArea.ps1) measured the contiguous caption hit target and dragged the window from its far end. All six drags preserved the window size.

| Trial | Window width | Tabs exposed by UI Automation | Grab handle / caption target | Drag offset | Window movement (px) |
| --- | ---: | ---: | ---: | ---: | ---: |
| Before registration | 825 DIP | 28 | 42 / 42 DIP | 41 DIP | +56, +28 |
| Before registration | 690 DIP | 28 | 42 / 42 DIP | 41 DIP | +56, +28 |
| Minimum set to 100 DIP | 825 DIP | 28 | 100 / 100 DIP | 99 DIP | +48, +24 |
| Minimum set to 100 DIP | 690 DIP | 24 | 100 / 100 DIP | 99 DIP | +48, +24 |
| After removal and restart | 825 DIP | 28 | 42 / 42 DIP | 41 DIP | +48, +24 |
| After removal and restart | 690 DIP | 28 | 42 / 42 DIP | 41 DIP | +56, +28 |

The first tab narrowed from 37 to 35 DIP at 825 DIP. At 690 DIP it was 32 DIP wide in all three runs. The configured window exposed 24 tabs to UI Automation after narrowing from 825 DIP with 28 tabs. The acceptance test observed the remaining caption space and the window rectangle directly.

The PDB-free mod raises the preferred width of the horizontal `FrameGrabHandle` during layout. It checks the Edge image hash, the handle's virtual method table entry and the complete preferred-size method. Chromium's horizontal strip also gives this child a preferred size and reserves that space during layout. [Chromium grab handle](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/frame/horizontal_tab_strip_region_view.cc#103)

The trial registration targeted only the copied executable and used the native pinned-tab setting of 72 DIP. The installed 0.2.3 mod was present in all three runs. The trial DLL appeared only in the configured run and was removed with its registration, test profiles and browser copy. These measurements cover a restored window at 200% scaling.

## 0.2.3 width-only settings

The Windhawk 1.7.3 settings parser found one setting, `pinnedTabWidth`, with 41 choices and a default of 72 DIP. The x64 build completed without compiler or linker warnings. The installed DLL was 71,168 bytes with SHA-256 `1F40C26FD8CB8C54B867FBEED4BE79C4183E5942AAF3662FA2CE6C3FC13BF449`.

The isolated test registration retained the obsolete `diagnosticOnly=1` value throughout the first six cases. Each run used a new Edge 158.0.4370.45 process with three horizontal pinned tabs and one regular tab at 200% scaling. UI Automation measured all four tabs after resizing the window and restoring its original size. The regular tab was 256 DIP wide in every case.

| Stored width | Width of each pinned tab | First regular tab, from window left |
| --- | ---: | ---: |
| Missing | 72 DIP | 204 DIP |
| 40 (string) | 40 DIP | 108 DIP |
| 32 (string) | 32 DIP | 84 DIP |
| 72 (restored) | 72 DIP | 204 DIP |
| 52 (legacy DWORD) | 52 DIP | 144 DIP |
| 73 (out of range) | 72 DIP | 204 DIP |
| 52 (updated installation, separate profile) | 52 DIP | 144 DIP |

The installed registration retained its enabled state and saved width of 52 DIP. Its settings key contained only `pinnedTabWidth`. In both English and Korean, the settings window passed Apply, Restore and failed-save checks against a test registry. The Start menu helper also displayed the saved 52 DIP and both buttons. The daily browser profile was not restarted.

## Edge Top Frame Customizer 이름 변경 검증

2026-12-02, Mod 0.2.2를 새 ID `local@edge-top-frame-customizer`로 x64 빌드해 설치했다. 번들 Clang 컴파일·링크가 경고 없이 성공했다. DLL은 71,680바이트이며 SHA-256은 `EDEA37CFD75AD5FFDCEA1180DD226EABC8C93CB1DF0366A67DBE42C0B82F4C7C`다. 이전 전후의 Windhawk 등록을 대조해 Mod ID와 DLL 파일명을 제외한 값이 일치하는지 확인했다.

- 새 시작 메뉴 항목이 지정한 설정 창에서 52 DIP, **적용**, **72 DIP로 복원**을 확인했다. 기존 Mod 활성 상태와 진단 모드 끄기도 확인했다.
- 별도 프로필에서 설치된 Edge를 실행해 새 이름의 DLL이 로드된 것을 확인했다. 가로 고정 탭 3개와 일반 탭 1개에서 시작 직후 고정 탭은 72 DIP, 첫 일반 탭은 창 기준 x=204 DIP였다. 창 너비를 줄였다 복원한 뒤 고정 탭은 각각 52 DIP, 첫 일반 탭은 x=144 DIP로 왼쪽으로 60 DIP 이동했다. 일반 탭 너비는 두 측정 모두 256 DIP였다.

## 설정 창의 재시작 안내 시험

2026-12-02, 전용 설정 창의 실제 버튼을 눌러 시험했다. 시험용 레지스트리를 사용하고 각 경우를 새 설정 창에서 확인했다.

| 조작 | 저장 결과 | 화면에서 확인한 안내 |
| --- | --- | --- |
| 52 DIP 선택 후 적용 | 52 DIP 저장 | `edge://restart`로 재시작하는 방법과 가로 고정 탭 3개 기준 첫 일반 탭이 왼쪽으로 약 60 DIP 이동한다는 안내 |
| 72 DIP로 복원 | 72 DIP 저장 | 같은 재시작 방법과 첫 일반 탭이 원래 위치로 돌아온다는 안내 |
| 버전이 일치하지 않는 시험용 Mod에서 적용 | 기존 값 52 DIP 유지 | 버전 오류만 표시 |

시작 메뉴 바로 가기가 가리키는 설치본을 별도로 열어 적용·복원 버튼과 지원 범위 문구를 확인했다. 설치본과 저장소 스크립트의 SHA-256이 일치했다. 확인 당시 일상용 Mod는 활성, 52 DIP, 진단 모드 끄기였다. 이번 시험은 설정 창과 설치본 확인까지 진행했다. 아래 탭 좌표는 앞선 격리 Edge 실측 결과다.

## 0.2.2 너비 설정과 복원

Windows x64 Edge 158.0.4370.45와 Windhawk 1.7.3에서 0.2.2를 컴파일하고 실제 엔진에서 시험했다. 배포 DLL은 71,680바이트이며 SHA-256은 `E4B905BC9C9D0DC0BCC177D9EA360D7014F455F77958F0896555A04DFAD1B3FB`다. 설치형 Windhawk의 기존 활성 상태와 진단 모드 끄기를 보존하고, 설치 당시 정수로 저장된 52 DIP를 선택 목록과 호환되는 문자열로 이관했다.

| 저장값 | 설정 형식 | 실제 고정 탭 너비 | 첫 일반 탭 x, 창 기준 |
| --- | --- | ---: | ---: |
| 32 | 목록 문자열 | 32 DIP | 84 DIP |
| 51 | 목록 문자열 | 51 DIP | 141 DIP |
| 72 | 목록 문자열 | 72 DIP | 204 DIP |
| 52 | 이전 버전의 DWORD | 52 DIP | 144 DIP |
| 31 / 73 / 32.5 | 각각 강제로 저장한 문자열 | 72 DIP | 204 DIP |
| 52 | 업데이트한 일상용 설치본, 별도 프로필에서 실행 | 52 DIP | 144 DIP |

192 DPI, 가로 고정 3개와 일반 1개인 격리 창을 사용했다. 창 너비를 줄였다 복원한 뒤 UI Automation과 네이티브 탭 좌표를 대조했다. 첫 51 DIP 시험과 재시험 일부에서 시작 직후 첫 배치는 72 DIP였고, 창 크기 변경 후 저장한 너비가 관측됐다. 일상용 프로필은 재시작하지 않았다.

- 설치된 확장에 들어 있는 설정 파서로 41개 선택지, 문자열 기본값 72, 한국어 필드명, Mod 버전을 검증했다.
- 전용 Windows Forms 창에서 이전 값 52를 불러오고 32 저장 → **72 DIP로 복원** → 다시 복원 → 71 저장을 실제 컨트롤로 시험했다. 별도의 시험 레지스트리에서 진단 설정이 유지됐고 31, 73, 32.5, abc, 032의 저장 호출은 모두 거절됐다. 설치한 설정 창에서도 현재 52, 너비 선택 목록, 저장 버튼과 복원 버튼이 실제 표시됨을 확인했다.
- Windhawk 1.7.3 기본 설정 폼은 선택 목록을 제공한다. 고급 YAML이나 레지스트리를 직접 편집해 목록 밖 값을 기록할 수 있어 Mod에서도 범위와 형식을 검사한다. [Windhawk 1.7.3 설정 화면 소스](https://github.com/ramensoftware/windhawk/blob/v1.7.3/src/vscode-windhawk-ui/apps/vscode-windhawk-ui/src/app/panel/ModDetailsSettings.tsx)

## Windhawk 적용 실측

2026-12-02, Windows 11의 실제 Edge 158.0.4370.45 x64와 Windhawk 1.7.3을 사용했다. 서명된 Edge 실행 파일과 같은 SHA-256의 DLL을 별도 경로에 복사하고, 임시 Windhawk 등록의 대상은 그 실행 파일 하나로 제한했다. 가로 고정 탭 3개와 일반 탭 1개, 터치 모드 끄기, 192 DPI, 창 크기 2400 × 1600 px로 맞췄다. 각 단계에서 브라우저 프로세스를 새로 시작하고, 창 너비를 1800 px로 줄였다가 복원했다. UI Automation과 네이티브 UI 검사기에서 읽은 경계, 같은 창의 실제 캡처, 로드된 Windhawk 엔진 및 시험 DLL을 대조했다.

| 순서 | 고정 탭 너비 | 고정 탭 중심 간격 | 첫 일반 탭 x, 컨테이너 기준 | 첫 일반 탭 x, 창 기준 | 원본 대비 왼쪽 이동 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 원본 | 72 DIP | 55 DIP | 165 DIP | 204 DIP (408 px) | 기준 |
| 0.2.0 진단 모드 | 72 DIP | 55 DIP | 165 DIP | 204 DIP (408 px) | 0 DIP |
| 0.2.0으로 40 DIP | 40 DIP | 23 DIP | 69 DIP | 108 DIP (216 px) | **96 DIP (192 px)** |
| 0.2.0으로 32 DIP | 32 DIP | 15 DIP | 45 DIP | 84 DIP (168 px) | **120 DIP (240 px)** |
| 임시 등록 제거 후 재시작 | 72 DIP | 55 DIP | 165 DIP | 204 DIP (408 px) | 0 DIP |

모든 가로 단계에서 일반 탭 너비는 256 DIP, 탭 높이는 41 DIP였다. 40 DIP에서는 고정 아이콘 세 개가 떨어져 보였다. 32 DIP에서는 16 DIP 아이콘의 중심 간격이 15 DIP로 줄어 이웃 아이콘의 외곽이 겹쳤다. 배포본 0.2.1에서는 확인된 40 DIP를 하한과 기본값으로 정했다. 32 DIP 측정은 시험판에서 얻은 값이다.

![원본과 40·32 DIP 시험의 동일 배율 실측 캡처](windhawk-width-measurements.png)

### 배포본 0.2.1 재시험

| 조건 | 실제 결과 |
| --- | --- |
| 가로 40 DIP | 첫 일반 탭 x=108 DIP 재현. 고정 A·B·C와 일반 탭의 중심에 순서대로 마우스 누름·뗌 메시지를 보낸 뒤, UI Automation에서 해당 탭이 선택됐음을 4회 모두 확인했다. |
| 가로 64 DIP | 고정 너비 64, 중심 간격 47, 첫 일반 탭 x=180 DIP. 원본 대비 24 DIP를 확보했다. |
| 설정 32 / 0 / −1 / 65 | 각각 새 프로세스에서 원본 고정 너비 72, 중심 간격 55, 첫 일반 탭 x=204 DIP였다. |
| 세로 모드에서 설정 40 | 기존 세로 탭 메뉴로 전환했다. 고정 탭 너비 32 DIP, 일반 탭 너비 239 DIP가 Mod 없는 대조 창과 일치했다. |
| 가로 분할 화면에서 설정 40 | 분할 탭 앞의 비분할 고정 3개는 40 DIP, 분할 양쪽 탭은 각각 136 DIP였다. 양쪽 경계는 창 기준 x=108 / 227 DIP. Mod 없는 대조군에서 각각 너비 136 DIP였다. |
| 복구 | 0.2.1 임시 등록과 DLL을 제거한 뒤 새 프로세스에서 고정 72 DIP, 첫 일반 탭 x=204 DIP를 확인했다. 엔진만 로드됐다. 기존 일상용 로컬 Mod 0.1.0의 등록과 설정은 보존했다. |

번들 Clang 20.1.3에서 C++23·x64·`-Wall`로 빌드했다. 컴파일·링크 종료 코드 0, 경고 0, DLL 71,168바이트, 시험 DLL SHA-256 `175E90D16D7573FE07B0B608D60506529D35CA56D1F88405523AD54ABAAC7F83`. `llvm-readobj`에서 초기화·설정 변경·해제 콜백과 `InternalWh_SetFunctionHook` import를 확인했다. 실제 엔진에서 로드한 파일은 이 해시와 대조한 빌드다. [설치 및 설정](../README.md) · [함수 ABI 검증](symbol-investigation.md#실제-후크의-abi와-적용-조건)

## 이전 무후킹 초안 0.1.0의 빌드와 초기화

| 검사 | 결과 |
| --- | --- |
| 메타데이터 및 설정 | 설치된 Editor 확장의 메타데이터 파서를 호출해 ID, 한국어 이름, 버전, `msedge.exe`, `x86-64`를 확인했다. 설정 블록은 YAML로 읽어 정수 32와 불리언 true를 검증했다. |
| x64 컴파일·링크 | 설치된 Editor 1.7.3의 `compileModInternal` 인수로 번들 Clang 20.1.3과 x64 `windhawk.lib`를 사용했다. C++23, 소스 표준 입력, 최적화 빌드의 종료 코드 0, 진단 출력 0, DLL 64,512바이트. |
| 재현 빌드 | 아래 PowerShell 명령처럼 같은 소스를 파일 인수로 전달해 별도 출력 경로에 빌드했다. 종료 코드 0, DLL 64,512바이트. |
| DLL 검사 | `llvm-readobj`에서 AMD64, 엔진이 찾는 `_Z10Wh_ModInitv` export를 확인했다. import DLL은 `msvcrt.dll`과 `KERNEL32.dll` 두 개였다. 너비 후킹 API import는 없었다. |
| 초기화 스모크 시험 | 독립 x64 프로세스에서 생성 DLL을 로드하고 엔진과 같은 export를 직접 호출했다. 반환값 0(`FALSE`). 디스어셈블리에서도 반환 레지스터를 0으로 설정하고 즉시 복귀했다. |
| Editor·엔진 통합 | Editor UI에서의 Ctrl+B, Windhawk를 통한 실제 Edge 프로세스 로드·언로드는 미실행. 빌드 결과와 직접 호출 결과의 검증 범위는 위와 같다. |

## 현재 배포본 재현 빌드

이름 변경 전의 빌드 해시와 실측 수치는 위 시험 당시의 기록이다. 다음 명령은 `edge-top-frame-customizer.wh.cpp`가 있는 폴더에서 실행한다. 출력 DLL은 임시 폴더에 생성된다.

```powershell
$compiler = Join-Path $env:ProgramFiles 'Windhawk\Compiler\bin\clang++.exe'
$engineLib = Join-Path $env:ProgramFiles 'Windhawk\Engine\1.7.3\64\windhawk.lib'
$source = (Resolve-Path '.\edge-top-frame-customizer.wh.cpp').Path
$output = Join-Path $env:TEMP 'edge-top-frame-customizer-build.dll'
$flags = @(
    '-std=c++23', '-O2', '-Wall', '-shared', '-DUNICODE', '-D_UNICODE',
    '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00', '-D_WIN32_IE=0x0A00',
    '-DNTDDI_VERSION=0x0A000008', '-D__USE_MINGW_ANSI_STDIO=0', '-DWH_MOD',
    '-DWH_MOD_ID=L"local@edge-top-frame-customizer"', '-DWH_MOD_VERSION=L"0.2.6"',
    $engineLib, '-x', 'c++', $source, '-include', 'windhawk_api.h',
    '-target', 'x86_64-w64-mingw32', '-lbcrypt', '-lshell32', '-lcomctl32', '-Wl,--export-all-symbols', '-o', $output
)
& $compiler @flags
if ($LASTEXITCODE -ne 0) { throw "Windhawk compile failed ($LASTEXITCODE)" }
```

## 원본 Edge 실측

별도 Windows 데스크톱의 임시 Edge 프로필에서 **터치 모드 → 끄기**를 선택한 뒤 완전히 닫았다. 같은 프로필을 재시작해 설정 화면의 ‘터치 모드 끄기’를 확인했다. 측정 실행에서는 로컬 테스트 페이지 4개를 열고 앞의 3개를 각각 Edge의 ‘탭 고정’ 메뉴로 고정했다. UI Automation에서 세 탭의 ‘고정됨’ 상태와 네 번째 일반 탭을 확인했다. 이 Mod는 설치하지 않은 상태였다.

창의 실제 크기는 2400 × 1600 px, 화면 좌표의 창 원점은 (20, 72) px였다. `GetDpiForWindow` 결과는 192 DPI(200%)였다. 화면 픽셀을 DIP로 환산할 때 `px × 96 / 192`를 사용했다. 아래 x 좌표는 모두 **창 왼쪽을 0으로** 환산했다.

| UI Automation 탭 요소 | 왼쪽 x (px) | 경계 너비 (px / DIP) | 중심 x (px) | 이전 고정 탭과 중심 간격 (px / DIP) |
| --- | ---: | ---: | ---: | ---: |
| 고정 A | 78 | 144 / 72 | 150 | — |
| 고정 B | 188 | 144 / 72 | 260 | 110 / 55 |
| 고정 C | 298 | 144 / 72 | 370 | 110 / 55 |
| 첫 일반 탭 | 408 | 512 / 256 | 664 | — |

첫 일반 탭은 창 왼쪽에서 **204 DIP** 지점에 시작했다. 세 고정 탭의 접근성 경계는 인접 경계와 각각 34 px 겹쳤다. 이 값들로는 내부 함수의 원본 반환값이나 클릭 영역의 소유권을 결정할 수 없다. 터치 모드를 기본 자동으로 둔 별도 실행에서도 같은 좌표가 나왔다.

아래는 이 시험 창에서 직접 캡처한 원본 탭 표시줄의 왼쪽 950 × 86 px이다. 왼쪽부터 고정 탭 3개와 `WIDTH-NORMAL` 일반 탭이다.

![터치 모드 끄기, 200% 배율에서 측정한 Edge 원본 탭 표시줄](baseline-tab-strip.png)

## 0.2.1 명세 인수 시험

| ID | 상태 | 관측 또는 미실행 이유 |
| --- | --- | --- |
| T01 진단 모드 | 원본 유지 확인 | 0.2.0 진단 모드로 엔진에 로드해 72 DIP / x=204 DIP 확인. 디버거에서 원본 크기 정보도 관측했다. Windhawk 로그 메시지 수집은 미실행이다. |
| T02 40 / 32 DIP | 공간 확보 실측 | 각각 96 / 120 DIP 왼쪽 이동. 32 DIP에서 인접 아이콘이 겹쳐 배포 하한은 40 DIP다. |
| T03 0 / 음수 / 범위 밖 | 통과 | 0.2.1에서 0, −1, 32, 65 모두 원본 좌표를 유지했다. |
| T04 일반 / 세로 / 분할 | 시험 조건 통과 | 일반 너비 256, 세로 고정 32, 가로 분할 양쪽 136 DIP. 고정 상태인 분할 쌍은 별도로 만들지 않았다. |
| T05 선택·클릭·드래그·메뉴 | 일부 확인 | 40 DIP에서 중심 클릭 네 번 모두 선택 성공. 겹친 경계 클릭, 드래그 재정렬 및 Mod가 켜진 상태에서 고정·해제 반복은 미실행이다. |
| T06 DPI·모니터 이동 | 일부 확인 | 실제 192 DPI에서 네이티브 DIP와 UI Automation px를 대조했다. 100/125/150%와 모니터 이동은 미실행이다. |
| T07 고정 탭 수·창 너비 | 일부 확인 | 3개 고정 상태에서 창 너비를 줄였다 복원했다. 1/10/20개, 최대화와 최소 창 너비는 미실행이다. |
| T08 여러 창·InPrivate·재시작 | 일부 확인 | 설정마다 격리 프로필의 브라우저를 재시작했다. 동시 여러 창과 InPrivate는 미실행이다. |
| T09 PDB 없음 / 미지원 빌드 | 일부 확인 | PDB 없이 정확한 이미지에서 함수 전체와 가상 메서드 참조의 유일성을 확인했다. 다른 실제 Edge 버전에서의 부정 시험은 미실행이다. |
| T10 비활성화·복구 | 통과 | 임시 Mod 등록을 제거하고 완전 재시작해 원본 x=204 DIP로 복구했다. |

## 후속 측정 방법

같은 테스트 프로필에서 창 원점·크기, 터치 모드, DPI, 활성 탭, 고정 탭 수를 동일하게 맞춘다. 원본 → 진단 → 40 DIP → 32 DIP → 비활성화 후 완전 재시작 순서로 경계·중심 좌표와 첫 일반 탭의 왼쪽 x를 기록한다. 각 단계에서 같은 영역을 캡처하고, 겹치는 구간은 양쪽에서 클릭해 실제 선택 탭을 확인한다. 안전 하한을 낮출 때는 아이콘 가시성과 드래그 시작 영역을 다시 확인한다. [후크 구현 전제](symbol-investigation.md) · [빌드별 승인 기준](compatibility.md)

## 네이티브 검사기의 Width 대조 시험

2026-12-02, 같은 터치 모드 끄기 테스트 프로필에서 192 DPI, 2400 × 1600 px 창, 가로 고정 3개와 일반 1개를 사용했다. 네이티브 UI 검사기로 **고정 탭 세 개의 공통 뷰 속성 `Width`만** 변경하고 UI Automation 경계와 창 캡처를 함께 확인했다. 각 설정 직후 측정한 다음 창 너비를 1100 px로 줄였다가 2400 px로 되돌려 레이아웃을 다시 계산시켰다. 아래는 Windhawk 후크를 적용하지 않은 진단 실험이다.

| 순서 | 고정 탭 경계 너비 (px / DIP) | 인접 고정 탭 중심 간격 (DIP) | 첫 일반 탭 시작 x, 창 기준 (DIP) | 확보 공간 (DIP) |
| --- | ---: | ---: | ---: | ---: |
| 원본 | 144 / 72 | 55 | 204 | 기준 |
| 40 DIP 지정 직후 | 80 / 40 | 55 | 204 | 0 |
| 창 크기 변경 후 | 144 / 72 | 55 | 204 | 0 |
| 32 DIP 지정 직후 | 64 / 32 | 55 | 204 | 0 |
| 창 크기 변경 후 | 144 / 72 | 55 | 204 | 0 |

네이티브 컨테이너 안에서 고정 탭의 x는 모든 단계에서 0 / 55 / 110 DIP, 첫 일반 탭의 x는 165 DIP였다. 탭 높이는 41 DIP로 유지됐다. 40·32 DIP 단계에서 캡처상 고정 탭 아이콘 세 개가 보이지 않았고, 재배치 후 다시 나타났다. 공통 뷰 너비를 수정하는 경로는 T02의 실제 공간 확보 기준을 충족하지 못했다. 이 대조 시험 당시에는 Windhawk 후크를 적용하지 않았다. 실제 후크 결과는 [Windhawk 적용 실측](#windhawk-적용-실측)에 기록했다.

![원본, 뷰 너비 40 DIP, 32 DIP, 창 크기 변경 후의 같은 Edge 창](native-width-comparison.png)

[공식 PDB 배포 경로, 가로·세로·분할 뷰 대조 및 ABI 조사](symbol-investigation.md#2026-12-02-추가-조사)

## 승격된 TTD 연결 시험

2026-12-02, Edge 158.0.4370.45 x64에서 Microsoft TTD 1.11.611.0과 WinDbg 번들 1.11.618.0으로 각각 연결을 시도했다. 두 번 모두 원본 고정 탭 72 DIP를 확인한 다음, 섀도 스택 보호를 활성화한 프로세스에 대한 녹화가 초기화 단계에서 거부됐다. 복원 동작을 담은 재생 파일은 0개였다.

**이전 TTD 실행에서 Windhawk의 40 / 32 DIP 확보 공간은 모두 미측정이었다.** 앞선 표의 0 DIP는 네이티브 검사기의 공통 뷰 속성을 변경한 별도 실험에서 관측한 값이다. [녹화기별 결과 및 원문 오류](symbol-investigation.md#관리자-권한-ttd-녹화-결과)

## Minimum drag area on a crowded horizontal strip

On December 2, 2026, Edge 158.0.4370.45 x64 was started with 28 local fixture tabs in a separate profile at 200% display scaling. The restored window was measured at 825 DIP wide, narrowed to 690 DIP, and measured again. The regular tabs were 32–37 DIP wide. The normally launched browser had Windhawk and the installed 0.2.3 mod loaded.

The [drag area acceptance test](../tests/Measure-EdgeDragArea.ps1) measures the contiguous Windows caption hit target on the horizontal centerline of the grab handle. It presses the left mouse button near the far end of the requested width, moves the pointer 64 pixels right and 32 down, releases it, and measures the actual window rectangle.

| Launch and layout | Window width | Fixture tabs reported by UI Automation | Grab handle | Draggable width | Drag point from start | Window displacement |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Normal, installed 0.2.3 | 825 DIP | 28 | 42 DIP | 42 DIP | 41 DIP | +56, +28 px |
| Normal, installed 0.2.3 | 690 DIP | 28 | 42 DIP | 42 DIP | 41 DIP | +56, +28 px |
| Isolated UI inspector, 58 DIP added to trailing layout margin | 825 DIP | 28 | 42 DIP | 100 DIP | 99 DIP | +56, +28 px |
| Same diagnostic window after resize | 690 DIP | 24 | 42 DIP | 100 DIP | 99 DIP | +56, +28 px |

The window retained its size during each drag. The normal launch passed the 42-DIP test and failed the 100-DIP test at both widths. The 100-DIP results came from editing the strip's layout margin in the native UI inspector. The normal-launch test rejects debugging flags. A Windhawk setting for the wider area remains unverified.

The [Chromium 158 horizontal strip source](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/frame/horizontal_tab_strip_region_view.cc#103) gives the grab handle a preferred size of 42 × 0 DIP. Both Edge runs reported a 42-DIP handle. Its accessible width alone would have missed the extra 58 DIP of usable caption space.

### Why the normal launch stayed at 42 DIP

The installed 0.2.3 mod changes the pinned-width field returned for an individual tab. It has no setting or call that writes the parent strip's trailing layout margin. The extra 58 DIP in the diagnostic run came from setting the parent layout's `InteriorMargin` in that test window. Opening a new window in a normal browser process did not apply that edit.

In the normal process, the tab strip and grab handle reported no separate native window handles through UI Automation. The accessible controls exposed no resize pattern. Those interfaces permitted measurement and hit testing, but did not provide a way to set the parent margin. The available build information did not identify a verified normal-launch setter. The checklist item stays open until the mod applies the margin on startup and passes the same resize and pointer-drag test.
