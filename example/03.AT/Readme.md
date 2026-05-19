# ESP32 LTE IP 확인 예제

ESP32에서 LTE 모듈을 켜고, AT 명령으로 SIM 상태와 네트워크 등록 상태를 확인한 뒤 IP 주소를 출력하는 예제입니다.

## 개발 환경

- **Board Manager**: `esp32 by Espressif Systems 3.3.8`
- **UART**: `Serial1`
- **Baudrate**: `115200`

## 핀 설정

| 이름 | 핀 번호 | 설명 |
|---|---:|---|
| `LTE_POWER_ON` | `5` | LTE 모듈 전원 제어 핀 |
| `U1_TX` | `17` | ESP32 TX, LTE RX에 연결 |
| `U1_RX` | `18` | ESP32 RX, LTE TX에 연결 |

## 동작 순서

```text
LTE 전원 ON
→ AT 응답 확인
→ SIM 카드 확인
→ 네트워크 등록 확인
→ APN 설정
→ PDP 활성화
→ IP 주소 출력
```

## 주요 상태

| 상태 | 설명 |
|---|---|
| `LTE_STATE_POWER_ON` | LTE 모듈 전원 켜기 |
| `LTE_STATE_AT_CHECK` | AT 명령 응답 확인 |
| `LTE_STATE_SIM_CHECK` | SIM 카드 준비 확인 |
| `LTE_STATE_NETWORK_CHECK` | LTE 네트워크 등록 확인 |
| `LTE_STATE_APN_SET` | APN 설정 |
| `LTE_STATE_PDP_ACT` | 데이터 연결 활성화 |
| `LTE_STATE_IP_CHECK` | IP 주소 확인 |
| `LTE_STATE_READY` | LTE 사용 준비 완료 |
| `LTE_STATE_ERROR` | 실패 후 재시도 |

## 사용한 주요 AT 명령

| 명령 | 설명 |
|---|---|
| `AT` | LTE 모듈 응답 확인 |
| `AT+CPIN?` | SIM 카드 상태 확인 |
| `AT+CGREG?` | 데이터망 등록 상태 확인 |
| `AT+QICSGP` | APN 설정 |
| `AT+QIACT=1` | PDP 활성화 |
| `AT+QIACT?` | IP 주소 확인 |

## APN 변경

기본 예제는 글로벌 SIM용 APN을 사용합니다.

```cpp
return AT_APN_GLOBAL;
```

사용하는 SIM에 맞게 아래처럼 바꿀 수 있습니다.

```cpp
return AT_APN_SKT;  // SKT
return AT_APN_KT;   // KT
return AT_APN_LGU;  // LGU+
```

## 예상 출력

```text
[LTE] example start
[LTE] power on
[LTE] AT OK
[LTE] SIM OK
[LTE] Network OK
[LTE] APN OK
[LTE] PDP OK
[LTE] IP: 10.xxx.xxx.xxx
```

## 참고

`setup()`에서는 시리얼과 UART만 초기화합니다.

LTE 연결 과정은 `loop()`에서 `lteTask()`가 상태 기계 방식으로 처리합니다.