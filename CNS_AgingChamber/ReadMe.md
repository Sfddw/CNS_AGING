# Read Me

### 작업내역

2021-11-01

- 알람이 설정되어 있지 않았는데 에러창이 뜰 때 알람창도 같이 뜨는 현상 수정:
  - 알람 설정 시간이 0일 경우 m_nAlarmTimeOut 값을 -1로 할당하고 알람 시간 계산에서 제외 했으나 
    타입(DWORD) 및 초기값(0) 문제로 발생하는 것으로 확인됨.
  - lpWorkInfo->m_nAlarmTotalTime 타입 수정. DWORD(unsigned long) -> long
  - lpWorkInfo->m_nAlarmTimeOut 초기값 수정. 0 -> -1

2021-11-10

- UDP 소켓 OnConnected 및 OnClsoe 이벤트 추가 및 연결 상태 변수 추가
- 소켓 Close 상태 체크 후 재연결 시도 추가

2021-11-22

- Alarm Log 따로 저장 추가

2021-11-23

- 전체 코드 서식 수정

2021-12-13

- 채널 ON/OFF 정보 동기화 메소드 분리

- 일부 메소드 RecvCh 오표기 -> RecvMain으로 수정

- UDP 응답 메시지 처리 Switch 코드 정리

2021-12-16

- GetTIckCount -> GetTickCount64 함수로 대체

- ThreadPatternRollingGroup A~F Thread 제어  코드 일치하도록 수정

- While(1) -> While(true) 표현식 수정

2021-12-23

- CCNS_AgingChamberDlg::Lf_updatePowerValue 함수 int to float 변환 static cast로 수정

2021-12-28

- CUDPSocket::SendToUDPRaw 메소드 삭제

2022-01-12

- ThreadPatternRollingGroup A~F Thread 제어 코드 오류 수정 (GRP-A만 컨트롤 됨)

2022-01-14

- Model Info - Scenario: 탭 오픈시 Step Enable 표시 안되는 버그 수정
- Model Info - Scenario: OnOff 설정 On일 때 딜레이 1초 미만 값 저장 방지
- Model Info - Scenario: 저장 후 시나리오 이름 사라지는 버그 수정

2022-02-24

- Error Dialog 및 Main Dialog Error 처리 동일하게 수정

2022-03-08

- T2CmdGen - "TE" (Chess Extension) 패턴 잘못된 데이터 길이 수정 (11 -> 13)

2022-03-16

- 이상 패턴 수정
  
  "RGB Gradation H" 1행 높이 수정  360 -> 1/3
  
  "STICKY J2.5" 열 너비 설정 오타 수정 48.8%% -> 48.8%

2022-03-17

- 에러메시지 출력 안됨 오류 수정 (연결 안된 채널 Clear 중 에러 정보 초기화 됨...)

2022-03-28

- T2CmdGen - "TE" 패턴 파싱 처리 삭제(사용되지 않음)

2022-03-30

- Pattern Info 메뉴 - 패턴 전환 중 이전 패턴과 겹쳐서 보이는 버그 Fix
  
  (CPatternInfo::Lf_drawPatternPreview - 전환 전 이전 패턴 지워 버리고 그리도록 수정)

- Pattern Info 메뉴 - 일부 패턴 깨짐 버그 Fix: "LC", "LR", "ER", "LV", "EV" 
  
  (원, 사각형, 수직선 패턴 채우기 옵션 시 Preview 영역 벗어나거나 깨지는 것을 확인.
  
  Pattern:: Line 패턴 Draw 관련 메소드 수정.)

- Pattern Info  메뉴 - 미구현 패턴 Preview 기능 구현: "LP" - Polygon Pattern
  
  (Pattern::drawPLine, drawPLine_Draw 메소드 구현 및 drawPattern 메소드 Layer-2 Draw 순서에 추가)

2022-04-01

- T2CmdGen - "TD" (Chess) 패턴 Typ 2 파싱 중 불필요한 처리 메소드 삭제 (T2CmdGen::Chess2Ascii)

- Pattern - "TD" 패턴 Typ2 Preview 누락 건 추가

2022-04-04

- Pattern Preview - "TD - Type3"  구현 추가

- Pattern Preview - "BS" 구현 오류 수정 (사용되지 않는 연산 삭제, font size 및 offset 점차 적으로 증가하지 않도록 수정,  화면 높이에 맞게 줄 생성하도록 변경)

2022-04-05

- Model Info - 시나리오탭 보지 않고 바로 저장할 경우 시나리오 정보 삭제되는 버그 수정(Scenario tab 생성시 시나리오 Step List 정보 불러 오도록 수정)

2022-04-27

- 중복 변수 제거
  
  - CCNS_AgingChamberApp::Lf_procParseFWVersion

- 반복된 코드 반복문으로 수정
  
  - CCNS_AgingChamberApp::Lf_procParseMeasurePower

- 사용되지 않는 인수 및 반환 제거
  
  - CCNS_AgingChamberApp::Lf_proc 메소드 9종

- 코드 단순화
  
  - CCNS_AgingChamberApp::Lf_proc 메소드 9종

2023-01-03

- 모델 변경 시 총 Aging Time 갱신되지 않는 현상 수정
  
  - Aging Time 표시 Text 갱신 메소드 분리
  
  - 모델 변경 이벤트 - Time 갱신 메소드 실행 추가
