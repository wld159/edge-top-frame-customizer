# Edge 고정 탭 너비 심볼 조사

2026-12-02에 설치된 Edge 158.0.4370.45 x64에서 가로 고정 탭의 레이아웃 너비(A)를 조사했다. 아래에는 현재 검증 결과와 앞선 PDB·TTD 조사 당시의 기록을 함께 남겼다.

## PDB 없이 검증한 Edge 158 가로 탭 경로

**Windhawk 0.2.1은 검증한 x64 DLL 한 개에서 가로·고정·비분할 탭의 크기 정보 첫 필드만 변경한다.** 2026-12-02 일반 권한 CDB로 격리 프로필의 호출, 출력 버퍼, 완성된 사각형을 관찰했다. 이 실행에 TTD 녹화는 필요하지 않았다. 아래 RVA는 같은 SHA-256 파일에서 조사 결과를 재확인하기 위한 좌표다. Mod 초기화는 파일 해시와 주 함수 본체 83바이트의 해시를 사용한다.

### Chromium 참조와 Edge에서 찾은 연결

참조는 Chromium 158.0.8127.88 커밋 `0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e`이다. Edge와의 대조에는 같은 커밋의 소스 네 파일을 Gitiles에서 다시 받아 사용했다.

1. Chromium은 슬롯마다 열림·고정·활성·분할 상태와 탭 크기 정보를 모은다. 닫힌 탭은 겹침 너비를 사용하고, 열린 고정 탭은 `pinned_tab_width`를 선택한다. 배치 루프는 사각형에 너비를 기록하고 다음 x에 현재 너비에서 겹침을 뺀 값을 더한다. [슬롯 구성](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout_helper.cc#243) · [너비 선택](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_width_constraints.cc#29) · [사각형 배치](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout.cc#139)
2. Edge의 읽기 전용 데이터에서 `tab_strip_layout_helper.cc`와 `slots_.size() == bounds.size()`를 찾았다. Capstone 5.0.7로 파일의 x64 명령을 디코딩하고 직접 분기 목적지를 따라갔다. 두 문자열이 같은 검사 루틴을 가리킨다. Edge는 소스 줄 번호 224를 전달하고 Chromium 참조에서는 203번째 줄에 해당 검사가 있다. 검사 실패 분기를 거꾸로 따라가면 슬롯 수와 결과 수를 비교하고 슬롯 모델에 16바이트 사각형을 복사하는 함수(`027BBCB0`)에 닿는다.
3. 이 함수가 호출하는 슬롯 구성 루틴(`010B0C16`)의 여러 호출자를 대조했다. RCX는 레이아웃 객체, RDX는 호출자가 준비한 결과 버퍼, R8은 가용 너비와 값 존재 여부를 묶은 값이다. 가용 너비 생략과 0을 서로 다르게 전달하는 호출도 확인했다. 슬롯당 16바이트 크기 정보를 얻어 64바이트 제약 레코드의 +0x28에 복사한다. 크기 선택 루틴(`010B1B1E`)은 열린 고정 레코드에서 해당 필드를 부동소수점으로 변환하고 XMM0에 결과를 반환한다.
4. Edge의 슬롯 구성 뒤에는 컨트롤러 모드에 따른 분기가 있다. 여러 슬롯의 사각형을 만드는 경로(`010B13F3`)는 RCX에 출력 버퍼, RDX에 제약 컨테이너, R8에 선택적 가용 너비를 받고 RAX로 출력 버퍼를 되돌린다. 분기된 코드에서 너비와 겹침의 차를 다음 x에 누적하는 연산을 확인했다. 세로 모드는 다른 경로를 탔다. Chromium 함수의 소스 이름을 확인된 Edge 심볼명으로 사용하지 않는다.

### 실제 후크의 ABI와 적용 조건

| 검증 대상 | 정적 근거와 실행 관측 |
| --- | --- |
| 대상 함수 | 탭 뷰 가상 메서드 슬롯 +0x398, 시험 빌드의 함수 시작 RVA `01041F00`. 호출자는 RCX에 탭 서브객체, RDX에 16바이트 출력 버퍼를 전달한다. 함수가 버퍼에 32비트 정수 네 개를 기록하고 같은 포인터를 RAX로 반환한다. 스칼라 정수 반환형으로 후킹하면 ABI가 달라진다. [Chromium 크기 필드 순서](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab.cc#996) |
| 가로와 세로 | 네이티브 스타일의 모드 질의 반환값을 읽었다. UI로 만든 가로 창에서는 1, 세로 창에서는 2였다. Mod는 1만 허용한다. 가로 고정·가로 일반 슬롯의 크기 정보는 모두 `[72,32,32,256]`, 세로는 `[32,32,32,240]` DIP였다. |
| 고정 여부 | Edge 자체의 고정 탭 표시 판단이 모델 데이터의 +0x168을 읽고, 현재 뷰 너비를 고정 너비 +30과 비교하는 코드를 확인했다. 기본 데이터 표현에서 해당 바이트는 세 고정 탭에서 1, 일반 탭에서 0이었다. 레이아웃 레코드의 별도 고정 상태와도 슬롯별로 대조했다. 모델 데이터 접근자가 대체 저장소를 선택할 수 있는 객체에서는 Mod가 원본을 유지한다. [Chromium의 고정 탭 표시 판단](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab.cc#1470) |
| 분할 여부 | 뷰의 분할 값 존재 바이트가 가로 비분할 탭에서 0, 분할 양쪽에서 1이었다. 분할 양쪽의 크기 정보는 `[64,30,32,136]` DIP였다. 원본 코드의 분할 너비 연산은 겹침의 절반을 감산한다. Mod는 분할 값이 있는 뷰를 제외한다. |
| 배치 결과 소비 | 창을 줄였다 복원했을 때 디버거로 읽은 최종 `(x, width)`는 `(0,72), (55,72), (110,72), (165,256)`이었다. 네이티브 검사기와 UI Automation에서도 좌표계 원점과 DPI를 맞추면 같은 값이 나왔다. |

전체 DLL SHA-256은 `3044A78C1082A84842ADC9CE5E6976653B78DE79FEAE08293CF9A2B800B36934`이다. PE 예외 테이블에서 길이 83바이트인 레코드는 7,393개였다. 대상 주 함수 본체 83바이트의 SHA-256은 `4D1FF0A0AB3EE52214E9EA89F292DECA74AD8677111F7D1B38663FD4F124AFA9`이며 파일에서 같은 바이트열은 한 번만 나타났다. 로드된 이미지에서도 함수 한 개와 `.rdata`의 가상 메서드 포인터 한 개를 모두 확인해야 후킹한다. 브라우저 하위 프로세스를 제외하고, 원본 결과의 고정 너비가 72 DIP이며 뷰 및 상태 조건이 맞을 때만 첫 필드를 대체한다. PDB의 decorated name은 확인하지 못했다. [Mod 소스](../edge-top-frame-customizer.wh.cpp) · [실제 Windhawk 시험](test-results.md#windhawk-적용-실측)

## 설치 환경

| 확인 항목 | 관측 결과 |
| --- | --- |
| 운영체제 | Windows 11 Pro 26H2, 26300.10075, x64 |
| `edge://version` | 임시 프로필의 headless Edge에서 158.0.4370.45 (공식 빌드) (64비트), V8 15.8.13.4 확인 |
| 실제 UI 프로세스 | 실행 중인 `msedge.exe` 브라우저 프로세스에 `--type` 없음. 하위 프로세스에서 `renderer`, `gpu-process`, `utility`, `crashpad-handler` 관측 |
| 실행 파일 | `C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe`, 파일 버전 158.0.4370.45 |
| 브라우저에 로드된 모듈 | `C:\Program Files (x86)\Microsoft\Edge\Application\158.0.4370.45\msedge.dll`, 파일·제품 버전 158.0.4370.45 |
| PE 및 서명 | AMD64 (0x8664), PE32+ (0x20B), 385,818,440바이트. Authenticode 서명자 Microsoft Corporation, 상태 Valid |
| DLL SHA-256 | `3044A78C1082A84842ADC9CE5E6976653B78DE79FEAE08293CF9A2B800B36934` |
| 도구 | Windhawk 엔진·Editor 1.7.3 설치 환경, 번들 Clang 20.1.3. WinDbg 패키지의 x64 CDB 10.0.29680.1004, Visual Studio의 LLVM 사용 |

## 일치하는 PDB 조회

PE 디버그 디렉터리의 CodeView RSDS 레코드를 직접 읽고 `llvm-readobj --coff-debug-directory`로 교차 확인했다. 파일명은 `msedge.dll.pdb`, GUID는 `8D7E7E79-EA57-D284-4C4C-44205044422E`, Age는 `1`이다. DLL 옆, Windhawk 심볼 캐시, Windows 디버거 캐시에서 일치 파일을 찾지 못했다.

CDB에서 디스크의 PE를 열고 빈 임시 캐시로 심볼 로드를 강제했다. SymSrv가 동일한 키로 PDB, 압축본, 포인터 파일을 요청한 결과는 `0x80190194`였다. `lmv m msedge`는 `(export symbols)`를 표시했고 `x msedge!*GetPinnedWidth*`는 일치 항목을 반환하지 않았다. 37개 PE export 이름에서도 `GetPinnedWidth`, `TabStyle`, `GetTabSizeInfo`를 찾지 못했다.

공식 서버에 독립적으로 GET을 보냈다. 아래 네 경로의 공통 접두사는 `https://msdl.microsoft.com/download/symbols/msedge.dll.pdb/8D7E7E79EA57D2844C4C44205044422E1/`이다.

| 요청한 파일 | 응답 |
| --- | --- |
| `msedge.dll.pdb` | HTTP 404 |
| `msedge.dll.pd_` | HTTP 404 |
| `file.ptr` | HTTP 404 |
| `msfz0/msedge.dll.pdb` | HTTP 404 |

같은 서버에 이 PC의 `ntdll.pdb` 키 `AAA781080E26D1896D5DAC94F17241D01`로 범위 GET을 보내 HTTP 206과 MSF 7.00 헤더를 확인했다. 이 결과는 조사 시점과 해당 Edge 키에 한정된다. [Microsoft 공개 심볼 서버](https://learn.microsoft.com/en-us/windows-hardware/drivers/debugger/microsoft-public-symbols)

## Chromium 158과 Edge 대조

비교 기준은 Edge 업데이트와 가까운 Chromium 태그 `158.0.8127.88`, 커밋 `0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e`이다. Edge 제품 버전에서 Chromium 패치 리비전을 일대일로 특정하지는 못했다. [Chrome 158 안정 채널 공지](https://chromereleases.googleblog.com/2026/11/stable-channel-update-for-desktop_01734282054.html)

| Chromium에서 확인한 경로 | 구현상 의미 |
| --- | --- |
| `TabStyle::GetPinnedWidth(const bool is_split) const` | 비정적 const 멤버 함수. 반환형은 int. 내용 너비 24에 좌우 inset을 더하고, 분할 탭이면 overlap의 절반을 뺀다. [선언](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/tabs/tab_style.h#121) · [구현](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/tabs/tab_style.cc#49) |
| `Tab::GetTabSizeInfo()` | 슬롯의 너비 정보를 만들 때 `split().has_value()`를 전달한다. 이 호출 자체가 가로 고정 탭의 증거가 되지는 않는다. 같은 파일의 아이콘 위치 계산에서도 고정 탭 너비를 참조한다. [호출부](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab.cc#996) · [아이콘 위치](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab.cc#1282) |
| `TabStripLayoutHelper` → `TabWidthConstraints` | 슬롯의 고정·열림·분할 상태와 크기 정보를 결합한다. 열린 고정 탭 분기에서 `pinned_tab_width`를 선택한다. [슬롯 상태](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout_helper.cc#261) · [너비 선택](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_width_constraints.cc#29) |
| `CalculateTabBounds` | 사각형의 width를 설정한 뒤 다음 슬롯의 x 좌표를 width에서 overlap을 뺀 만큼 이동한다. 경계 너비와 중심 간격을 따로 측정하는 이유다. [슬롯 배치](https://chromium.googlesource.com/chromium/src/+/0cefb18236a23db1ebb6b2bc040fbbaf8cbe759e/chrome/browser/ui/views/tabs/tab_strip_layout.cc#139) |

**첫 조사에서 확인한 바이너리 정보**는 x64 PE와 공개 export까지다. 대상 함수의 decorated name, 주소, 멤버 여부와 인수·반환형, 호출 규약, 인라인·대체 구현 여부, 가로 전용 호출자와 분할·세로 탭 공유 여부는 미확인이다. 원본 반환값과 DIP 단위 역시 미확인이다. Chromium 소스에서 Edge ABI를 도출하거나 DLL에서 바이트 패턴을 검색하지 않았다. 첨부 그림의 52 DIP는 시뮬레이션 가정값이다.

## 초기 Windhawk 계약 및 단계별 구현 계획

설치된 `Compiler/include/windhawk_utils.h`에서 `WindhawkUtils::HookSymbols`의 모듈·심볼 배열·개수·옵션 인수를 확인했다. `windhawk_api.h`에서 `Wh_FindFirstSymbol`과 `Wh_SetFunctionHook`의 선언을 확인했다. 1.7.3 엔진은 C++ 진입점 `BOOL Wh_ModInit()`을 호출하고 반환값을 초기화 결과로 사용한다. 설치 템플릿에는 인수 없는 `void Wh_ModSettingsChanged()`가 있다. 이 초안은 초기화를 거절하므로 해제·설정 변경 콜백이 필요하지 않다. [Windhawk 1.7.3 엔진](https://github.com/ramensoftware/windhawk/blob/v1.7.3/src/windhawk/engine/mod.cpp#L1097) · [공식 생명주기](https://github.com/ramensoftware/windhawk/wiki/Creating-a-new-mod#callback-functions)

1. **환경·심볼 조사** — 설치 버전, 로드 모듈, RSDS, 심볼 서버, Chromium 레이아웃 호출부를 대조한다. 158.0.4370.45 결과는 위와 같다.
2. **무후킹 골격** — x64 Editor 설정으로 빌드하고, DLL의 실제 초기화 export와 반환값을 검증한다. [빌드·시험 기록](test-results.md)
3. **진단 후크** — 일치 PDB와 호출부로 ABI, 가로·고정·비분할 컨텍스트, 레이아웃 단위를 먼저 검증한다. 로드 시점과 UI 프로세스도 확인한 뒤 승인된 빌드에서만 심볼로 진단 후크를 등록한다. 원본 반환값을 보존한 채 격리된 프로필에서 가로·세로·분할 탭의 호출을 비교한다. 현재는 PDB 확보 단계에서 보류했다.
4. **너비 적용** — 원본 함수를 먼저 호출한다. 진단 모드, 제외 컨텍스트, 유효하지 않은 요청 또는 비양수 원본이면 원본을 반환한다. 승인된 컨텍스트에서는 원본과 유효한 요청 중 작은 값을 사용한다. 설정은 시작 시 한 번 읽고 너비 계산 중 I/O나 반복 로그를 피한다.
5. **인수 시험** — 동일 창·DPI·탭 구성으로 원본 → 40 → 32 DIP 순서로 적용한다. 경계, 중심 간격, 첫 일반 탭 시작 위치를 기록한다. 클릭 영역과 아이콘이 온전히 유지되는 범위에서 하한을 정하고 비활성화·완전 재시작까지 검증한다. [시험 항목](test-results.md) · [재검증 절차](compatibility.md)

## 2026-12-02 추가 조사

### 다른 공식 PDB 경로

DLL의 SHA-256과 RSDS를 다시 확인한 후 같은 키로 재조회했다. 공개 SymSrv의 PDB·압축본·포인터·MSFZ 경로는 모두 HTTP 404였고, 같은 서버의 `ntdll.pdb` 대조 요청은 HTTP 206이었다. Microsoft가 문서화한 2단계 저장소의 `index2.txt`와 해당 키의 2단계 경로도 404였다. [공개 심볼 서버](https://learn.microsoft.com/en-us/windows-hardware/drivers/debugger/microsoft-public-symbols) · [SymStore 디렉터리 구조](https://learn.microsoft.com/en-us/windows-hardware/drivers/debugger/symbol-store-folder-tree)

| 추가로 확인한 경로 | 158.0.4370.45 x64 결과 |
| --- | --- |
| Edge for Business 공식 배포 | Stable / Windows / x64 항목의 산출물은 MSI 한 개였다. 실제 패키지의 크기 294,813,696바이트와 SHA-256 `8BFCCAF626627E37B72E3E57108530B1479FAC5710F939E528866CC1095CA172`이 배포 메타데이터와 일치했다. 설치하지 않고 MSI의 Binary 스트림, 바깥 설치 아카이브(105개 항목), 내부 `MSEDGE.7z`(520개 항목)를 읽었다. 내부에 해당 `msedge.dll`이 있었고 PDB·MAP·DBG·SYM 파일은 없었다. [공식 배포 목록](https://edgeupdates.microsoft.com/api/products?view=enterprise) |
| 설치된 EdgeCore / WebView2 Runtime | `EdgeCore\158.0.4370.45`, `EdgeCore\Optimized`, `EdgeWebView\Application\158.0.4370.45`의 DLL은 브라우저 DLL과 SHA-256·GUID·Age가 모두 같았다. 이 설치 디렉터리에서 PDB를 찾지 못했다. |
| Microsoft Third Party Source | 공개 카탈로그에서 정확한 버전 문자열과 `msedge.dll.pdb`를 각각 조회했다. 두 검색 모두 0건이었다. Google의 심볼 서버는 Google Chrome 릴리스용이며 NuGet.org의 심볼 서버는 Portable PDB를 취급한다. [Microsoft 소스 카탈로그](https://opensource.microsoft.com/3pc/) · [Chrome 심볼 배포 범위](https://www.chromium.org/developers/how-tos/debugging-on-windows/) · [NuGet 심볼 형식](https://learn.microsoft.com/en-us/nuget/create-packages/symbol-packages-snupkg) |
| Microsoft Edge 개발자 지원 | 비즈니스 지원을 통해 이 GUID·Age의 공개 심볼 게시 여부를 문의할 수 있다. Microsoft가 해당 파일을 제공한다는 확인은 없으며 문의를 전송하지 않았다. [Edge 개발자 지원](https://developer.microsoft.com/en-us/microsoft-edge/support/) |

### PDB 없이 확인한 실제 Edge 호출 문맥의 범위

Chromium의 네이티브 UI DevTools를 격리된 Edge에서 열었다. OS 접근성 트리로 테스트 탭의 고정 상태를 확인하고, 네이티브 트리로 같은 탭의 클래스·부모·배치 좌표를 읽었다. [Chromium 네이티브 UI 검사기](https://www.chromium.org/developers/how-tos/inspecting-ash/)

| 실제로 만든 상태 | 관측한 뷰와 배치 |
| --- | --- |
| 가로 고정 3개 + 일반 1개 | 네 탭 모두 `EdgeTabStripRegionView → EdgeTabStrip → EdgeTabContainerImpl → EdgeTab` 안에 있다. 컨테이너 기준 고정 탭의 x는 0 / 55 / 110, width는 각각 72 DIP. 일반 탭의 x는 165, width는 256 DIP였다. |
| 세로 탭 | Edge 메뉴의 ‘세로 탭 켜기’를 실행했다. 고정 탭은 `EdgeVerticalTabContainerView → ContentsBackgroundView → EdgeTabStrip → EdgeTabContainerImpl → EdgeTab` 아래에 있고 세 개 모두 32 × 32 DIP였다. 가로 모드와 같은 세 클래스가 다시 나타났다. |
| 가로 분할 화면 | 일반 탭 안의 시험 링크에서 ‘분할 화면 창에서 링크 열기’를 실행했다. 고정 3개에 이어 `EdgeTab` 두 개가 같은 가로 컨테이너 아래에 나타났다. 각각 width 136 DIP, x는 165 / 284 DIP였다. |

뷰 계층으로 가로·세로의 표시 위치를 구분할 수 있다. 하지만 가로 일반·고정 탭과 분할 화면에서도 같은 탭 클래스가 쓰이며, 원본 너비 계산 함수가 호출될 때 이 뷰나 고정·분할 상태가 인수로 전달되는지는 확인되지 않았다. 노출된 메타데이터에는 `EdgeTab`의 일반 `Width`, 컨테이너의 `AvailableWidthForTabContainer` 등이 있고, 검사한 탭·컨테이너·스트립에는 고정 탭의 레이아웃 너비를 지정하는 전용 속성이 없었다. 일반 `Width`를 변경한 대조 시험에서는 일반 탭 앞으로 공간이 생기지 않았다. [40 / 32 DIP 실측](test-results.md#네이티브-검사기의-width-대조-시험)

**실행 추적과 바이너리 메타데이터.** 격리 프로필에서 `views,ui,browser` 범주로 8초간 수집한 추적에는 이벤트 17,567개가 있었다. `BrowserViewLayout::LayoutTabStripRegion` 19회와 `EdgeTab`의 `View::LayoutImmediately` 50회를 확인했다. 이 기록에는 고정 탭의 너비를 산출한 호출의 인수·반환값이 없었다. DLL의 COFF 심볼 수는 0이다. PE의 x64 예외 테이블에는 1,598,833개 레코드, POGO에는 89개 그룹이 있었다. 이들로 대상 함수와 C++ 시그니처를 식별할 수 없었다. 인라인으로 사라졌을 가능성도 열려 있다. [x64 예외 처리](https://learn.microsoft.com/en-us/cpp/build/exception-handling-x64) · [x64 호출 규약](https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention)

**남은 PDB 없는 검증 방법.** WinDbg Time Travel Debugging(TTD)에서 격리된 탭의 재배치 시점부터 너비를 쓴 연산과 그 입력을 역추적하는 방법이 있다. 독립 함수가 존재한다면 복수 호출자의 인수 전달과 반환값 소비를 대조하고, 일반·세로·분할과 가로 고정 사례에서 적용할 경계를 확인해야 한다. 마지막으로 재시작 후에도 고정 RVA 없이 같은 함수를 식별할 근거가 필요하다. 앞선 조사 당시 세션은 비승격 상태였고 설치된 `TTD.exe` 직접 실행도 액세스 거부로 끝났다. Microsoft는 녹화에 승격된 디버거를 요구한다. TTD 녹화는 수행하지 않았으며, 녹화에 성공하더라도 독립 함수나 식별 경로가 존재한다는 보장은 없다. [TTD 메모리 접근 타임라인](https://learn.microsoft.com/en-us/windows-hardware/drivers/debuggercmds/windbg-timeline-preview) · [TTD 녹화 권한](https://learn.microsoft.com/en-us/windows-hardware/drivers/debuggercmds/time-travel-debugging-troubleshooting)

## 관리자 권한 TTD 녹화 결과

2026-12-02 10:57~10:59 KST에 일반 권한으로 실행한 Edge 158.0.4370.45의 격리 프로필에 TTD 녹화기만 `RunAs`로 승격하여 연결했다. 각 실행에서 브라우저 PID와 테스트 프로필 경로를 대조했다. UI Automation과 네이티브 검사기에서 가로 고정 탭 3개 각각 72 DIP, 중심 간격 55 DIP, 첫 일반 탭의 창 기준 시작 위치 204 DIP를 확인했다. 배율은 200%였다.

| 녹화기 | 대상 브라우저 PID | 녹화 초기화 결과 | 재생 가능한 .run |
| --- | ---: | --- | ---: |
| Microsoft 단독 배포 TTD 1.11.611.0 | 51420 | 섀도 스택이 활성화된 대상의 녹화를 지원하지 않는다는 오류 | 0개 |
| WinDbg 1.2611.4001.0에 포함된 TTD 1.11.618.0 | 52100 | 동일 오류 | 0개 |

두 번째 실행에서는 `GetProcessMitigationPolicy(ProcessUserShadowStackPolicy)`로 대상 PID를 직접 조회했다. 원시 플래그는 `0x105`, `EnableUserShadowStack`은 1이었다. WindowsApps 패키지 경로에서 녹화기를 직접 시작하는 단계는 액세스 거부로 끝나, 설치된 x64 녹화기 파일을 별도 작업 폴더에 복사하고 원본과 SHA-256 및 Microsoft 서명을 대조한 뒤 실행했다. 이 실행에서 녹화기 자체의 로그에 다음 사유가 남았다. [Windows 섀도 스택 정책](https://learn.microsoft.com/en-us/windows/win32/api/winnt/ns-winnt-process_mitigation_user_shadow_stack_policy) · [WinDbg 릴리스 노트](https://learn.microsoft.com/en-us/windows-hardware/drivers/debugger/windbg-release-notes)

```text
Error: Process with Id 52100 has shadow stacks enforcement enabled and therefore is not supported for recording
```

두 녹화기의 종료값은 `0x80004005`였다. 로그에 출력 예정 경로가 언급됐지만 실제 디렉터리에는 재생 가능한 `.run`이 없었다. 제어기는 TTD의 `-onInitCompleteEvent` 신호를 받은 후에만 40 DIP 진단 변경과 리사이즈를 수행하도록 구성했으므로, 이번 두 실행은 그 전에 종료됐다. 테스트 프로세스도 모두 종료됐다. [Microsoft TTD 연결 및 초기화 옵션](https://learn.microsoft.com/en-us/windows-hardware/drivers/debuggercmds/time-travel-debugging-ttd-exe-command-line-util)

이 빌드에서 사용자 모드 섀도 스택을 유지한 채 녹화 가능한 도구 또는 같은 바이너리의 함수 식별 자료가 있어야 역추적을 이어갈 수 있다. 72 DIP를 복원한 명령, 가로 고정 전용 호출자, 인수와 반환형은 미검증이다. Windhawk 후크 적용과 40 / 32 DIP의 실제 확보 공간 측정은 보류했다.
