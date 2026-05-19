#include "lte_command.h"

/**
*  @brief Build 환경
*  - Board Manager : esp32 (by Espressif Systems) "ver 3.3.8"
*/

/**
 * @brief Pin 번호 정의
 */
// LTE
#define LTE_POWER_ON  5

// UART
#define U1_TX         17
#define U1_RX         18
#define U1_BAUD       115200

#define LTE_RESP_BUF_SIZE 256 // LTE 응답 저장 버퍼 크기
#define LTE_IP_BUF_SIZE    16 // IP 주소 저장 버퍼 크기

/**
 * @brief LTE 상태 정의
 */
typedef enum
{
  LTE_STATE_IDLE,          // 아무 작업도 하지 않는 상태
  LTE_STATE_POWER_ON,      // LTE 모듈 전원을 켠 상태
  LTE_STATE_AT_CHECK,      // AT 명령 응답 확인 상태
  LTE_STATE_SIM_CHECK,     // SIM 카드 확인 상태
  LTE_STATE_NETWORK_CHECK, // LTE 네트워크 등록 확인 상태
  LTE_STATE_APN_SET,       // APN 설정 상태
  LTE_STATE_PDP_ACT,       // PDP 활성화 상태
  LTE_STATE_IP_CHECK,      // IP 주소 확인 상태
  LTE_STATE_READY,         // LTE 사용 준비 완료 상태
  LTE_STATE_ERROR          // 에러 발생 상태
} LteState_t;

HardwareSerial lte_uart(1); // UART 1번 선언

static LteState_t lte_state = LTE_STATE_IDLE;       // 현재 LTE 상태
static uint32_t lte_pre_time = 0;                   // 이전 시간 저장
static uint8_t lte_retry_count = 0;                 // 재시도 횟수 저장
static bool lte_power_enabled = false;              // LTE 모듈 전원 상태

static char lte_response[LTE_RESP_BUF_SIZE] = {0};  // LTE 모듈 응답 저장 공간
static char lte_ip[LTE_IP_BUF_SIZE] = {0};          // LTE IP 주소 저장 공간

static void ltePowerOn(void);
static void lteTask(void);
static bool lteSendAt(const char *cmd, const char *expect, uint32_t timeout_ms);
static bool lteParseIp(const char *response);
static const char *lteGetApnCmd(void);

void setup()
{
  Serial.begin(115200); // PC 시리얼 모니터 시작

  lte_uart.begin(U1_BAUD, SERIAL_8N1, U1_RX, U1_TX); // LTE UART 시작

  Serial.println();
  Serial.println("[LTE] example start");

  lte_state = LTE_STATE_POWER_ON; // LTE 상태 기계 시작
}

void loop()
{
  lteTask(); // LTE 상태 기계 실행
}

/**
 * @brief LTE 상태 기계 함수
 */
static void lteTask(void)
{
  switch (lte_state)
  {
    case LTE_STATE_IDLE:
    {
      // 대기 상태입니다.
    }
    break;

    case LTE_STATE_POWER_ON:
    {
      if (!lte_power_enabled) // LTE 전원이 꺼져 있다면
      {
        ltePowerOn(); // LTE 전원 켜기
        lte_pre_time = millis(); // 현재 시간 저장
        Serial.println("[LTE] power on");
      }

      if (millis() - lte_pre_time >= 1000) // 전원 켠 뒤 1초 기다림
      {
        lte_retry_count = 0; // 재시도 횟수 초기화
        lte_state = LTE_STATE_AT_CHECK; // AT 확인 상태로 이동
      }
    }
    break;

    case LTE_STATE_AT_CHECK:
    {
      if (lteSendAt(AT_TEST, RSP_OK, TIMEOUT_AT_BASIC)) // AT 응답 확인
      {
        Serial.println("[LTE] AT OK");
        lte_retry_count = 0;
        lte_state = LTE_STATE_SIM_CHECK;
      }
      else
      {
        lte_retry_count++;

        if (lte_retry_count >= RETRY_SIM)
        {
          Serial.println("[LTE] AT failed");
          lte_state = LTE_STATE_ERROR;
        }
      }
    }
    break;

    case LTE_STATE_SIM_CHECK:
    {
      if (lteSendAt(AT_SIM_CHECK, RSP_SIM_READY, TIMEOUT_AT_BASIC)) // SIM 준비 확인
      {
        Serial.println("[LTE] SIM OK");
        lte_retry_count = 0;
        lte_state = LTE_STATE_NETWORK_CHECK;
      }
      else
      {
        lte_retry_count++;

        if (lte_retry_count >= RETRY_SIM)
        {
          Serial.println("[LTE] SIM failed");
          lte_state = LTE_STATE_ERROR;
        }
      }
    }
    break;

    case LTE_STATE_NETWORK_CHECK:
    {
      if (lteSendAt(AT_PS_REG, RSP_OK, TIMEOUT_AT_BASIC)) // 네트워크 등록 상태 확인
      {
        if (strstr(lte_response, ",1") || strstr(lte_response, ",5")) // 등록 완료 확인
        {
          Serial.println("[LTE] Network OK");
          lte_retry_count = 0;
          lte_state = LTE_STATE_APN_SET;
        }
        else
        {
          lte_retry_count++;
        }
      }
      else
      {
        lte_retry_count++;
      }

      if (lte_state == LTE_STATE_NETWORK_CHECK)
      {
        if (lte_retry_count >= RETRY_REG)
        {
          Serial.println("[LTE] Network failed");
          lte_state = LTE_STATE_ERROR;
        }
        else
        {
          delay(POLL_REG_INTERVAL); // 다음 등록 확인 전 잠시 대기
        }
      }
    }
    break;

    case LTE_STATE_APN_SET:
    {
      if (lteSendAt(lteGetApnCmd(), RSP_OK, TIMEOUT_AT_BASIC)) // APN 설정
      {
        Serial.println("[LTE] APN OK");
        lte_state = LTE_STATE_PDP_ACT;
      }
      else
      {
        Serial.println("[LTE] APN failed");
        lte_state = LTE_STATE_ERROR;
      }
    }
    break;

    case LTE_STATE_PDP_ACT:
    {
      if (lteSendAt(AT_PDP_ACT, RSP_OK, TIMEOUT_PDP_ACT)) // PDP 활성화
      {
        Serial.println("[LTE] PDP OK");
        lte_state = LTE_STATE_IP_CHECK;
      }
      else
      {
        Serial.println("[LTE] PDP failed");
        lte_state = LTE_STATE_ERROR;
      }
    }
    break;

    case LTE_STATE_IP_CHECK:
    {
      if (lteSendAt(AT_PDP_CHECK, RSP_OK, TIMEOUT_AT_BASIC)) // IP 확인
      {
        if (lteParseIp(lte_response)) // IP 주소 추출
        {
          Serial.print("[LTE] IP: ");
          Serial.println(lte_ip);
          lte_state = LTE_STATE_READY;
        }
        else
        {
          Serial.println("[LTE] IP parse failed");
          lte_state = LTE_STATE_ERROR;
        }
      }
      else
      {
        Serial.println("[LTE] IP check failed");
        lte_state = LTE_STATE_ERROR;
      }
    }
    break;

    case LTE_STATE_READY:
    {
      // LTE가 준비된 상태입니다.
    }
    break;

    case LTE_STATE_ERROR:
    {
      Serial.println("[LTE] retry after 3 sec");

      delay(3000); // 3초 기다렸다가 다시 시도

      lte_retry_count = 0;
      lte_state = LTE_STATE_POWER_ON;
    }
    break;
  }
}

/**
 * @brief LTE 모듈 전원을 켭니다.
 */
static void ltePowerOn(void)
{
  lte_power_enabled = true;         // LTE 전원이 켜졌다고 표시
  pinMode(LTE_POWER_ON, OUTPUT);    // LTE 전원 핀을 출력으로 설정
  digitalWrite(LTE_POWER_ON, HIGH); // LTE 전원 켜기
}

/**
 * @brief LTE 모듈에 AT 명령을 보내고 원하는 응답이 오는지 확인합니다.
 */
static bool lteSendAt(const char *cmd, const char *expect, uint32_t timeout_ms)
{
  uint32_t start_time = millis(); // 시작 시간 저장
  uint16_t index = 0;             // 응답 저장 위치

  memset(lte_response, 0, sizeof(lte_response)); // 이전 응답 삭제

  while (lte_uart.available() > 0) // 남아있는 이전 데이터 삭제
  {
    lte_uart.read();
  }

  lte_uart.print(cmd); // LTE 모듈에 AT 명령 전송

  while (millis() - start_time < timeout_ms) // 응답 대기
  {
    while (lte_uart.available() > 0) // 수신 데이터가 있다면
    {
      char c = (char)lte_uart.read(); // 문자 1개 읽기

      if (index < LTE_RESP_BUF_SIZE - 1) // 버퍼 넘침 방지
      {
        lte_response[index++] = c;       // 응답 저장
        lte_response[index] = '\0';      // 문자열 끝 표시
      }
    }

    if (strstr(lte_response, expect)) // 원하는 응답 확인
    {
      return true;
    }

    if (strstr(lte_response, RSP_ERROR)) // 에러 응답 확인
    {
      return false;
    }

    delay(1);
  }

  return false;
}

/**
 * @brief LTE 응답 문자열에서 IP 주소만 뽑아냅니다.
 */
static bool lteParseIp(const char *response)
{
  const char *start = strchr(response, '"'); // 첫 번째 큰따옴표 찾기

  if (start == NULL)
  {
    return false;
  }

  start++;

  const char *end = strchr(start, '"'); // 두 번째 큰따옴표 찾기

  if (end == NULL)
  {
    return false;
  }

  uint8_t length = end - start; // IP 문자열 길이 계산

  if (length >= LTE_IP_BUF_SIZE)
  {
    length = LTE_IP_BUF_SIZE - 1;
  }

  strncpy(lte_ip, start, length); // IP 주소 복사
  lte_ip[length] = '\0';          // 문자열 끝 표시

  return true;
}

/**
 * @brief 사용할 APN 명령을 선택합니다.
 */
static const char *lteGetApnCmd(void)
{
  return AT_APN_GLOBAL; // 사용하는 SIM에 맞게 AT_APN_SKT, AT_APN_KT 등으로 변경
}