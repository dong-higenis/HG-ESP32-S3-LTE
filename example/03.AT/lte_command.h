#ifndef LTE_COMMAND_H_
#define LTE_COMMAND_H_

/**
 * @brief LTE 모듈의 응답 메시지
 */
#define RSP_OK              "OK"            // 명령이 정상 처리되었을 때 LTE 모듈이 보내는 응답
#define RSP_ERROR           "ERROR"         // 명령 처리에 실패했을 때 LTE 모듈이 보내는 응답
#define RSP_SIM_READY       "+CPIN: READY"  // SIM 카드가 정상적으로 준비되었을 때 나오는 응답

/**
 * @brief LTE 모듈 브링업을 위한 AT 명령어
 */
#define AT_TEST             "AT\r"          // LTE 모듈이 응답하는지 확인하는 기본 테스트 명령
#define AT_SIM_CHECK        "AT+CPIN?\r"    // SIM 카드가 준비되었는지 확인하는 명령
#define AT_CS_REG           "AT+CREG?\r"    // 회선 교환망 등록 상태 확인 명령, 일반 음성망 등록 확인용
#define AT_PS_REG           "AT+CGREG?\r"   // 패킷 교환망 등록 상태 확인 명령, 데이터망 등록 확인용
#define AT_EPS_REG          "AT+CEREG?\r"   // LTE EPS망 등록 상태 확인 명령
#define AT_SIGNAL_QUALITY   "AT+CSQ\r"      // LTE 신호 세기 확인 명령
#define AT_OPERATOR_CHECK   "AT+COPS?\r"    // 현재 연결된 통신사 확인 명령
#define AT_NW_INFO          "AT+QNWINFO\r"  // 현재 LTE 네트워크 정보 확인 명령

/**
 * @brief SIM 카드 APN 타입 정의
 * @details 사용하는 통신사 SIM에 맞는 APN 명령을 선택해서 사용합니다.
 */
#define AT_APN_SKT          "AT+QICSGP=1,1,\"lte.sktelecom.com\",\"\",\"\",0\r"       // SKT 일반 LTE SIM APN 설정
#define AT_APN_SKT_IOT      "AT+QICSGP=1,1,\"iot.sktelecom.com\",\"\",\"\",0\r"       // SKT IoT SIM APN 설정
#define AT_APN_KT           "AT+QICSGP=1,1,\"lte.ktfwing.com\",\"\",\"\",0\r"         // KT 일반 LTE SIM APN 설정
#define AT_APN_KT_IOT       "AT+QICSGP=1,1,\"iot.ktfwing.com\",\"\",\"\",0\r"         // KT IoT SIM APN 설정
#define AT_APN_LGU          "AT+QICSGP=1,1,\"internet.lguplus.co.kr\",\"\",\"\",0\r"  // LGU+ 일반 LTE SIM APN 설정
#define AT_APN_LGU_IOT      "AT+QICSGP=1,1,\"iot.lguplus.co.kr\",\"\",\"\",0\r"       // LGU+ IoT SIM APN 설정
#define AT_APN_GLOBAL       "AT+QICSGP=1,1,\"mobile\",\"\",\"\",0\r"                  // 기타 글로벌 SIM APN 설정

/**
 * @brief PDP context 관련 명령어
 * @details PDP는 LTE 데이터 통신을 하기 위한 연결 설정입니다.
 */
#define AT_PDP_ACT          "AT+QIACT=1\r"    // PDP context를 활성화하여 데이터 통신을 시작하는 명령
#define AT_PDP_CHECK        "AT+QIACT?\r"     // 현재 PDP 상태와 할당된 IP 주소를 확인하는 명령
#define AT_PDP_DEACT        "AT+QIDEACT=1\r"  // PDP context를 비활성화하여 데이터 통신을 끊는 명령

/**
 * @brief Timeout과 재시도 횟수
 */
#define TIMEOUT_AT_BASIC     300      // 기본 AT 명령 응답을 기다리는 시간, 단위 ms
#define TIMEOUT_PDP_ACT      150000   // PDP 활성화 응답을 기다리는 시간, 단위 ms
#define POLL_REG_INTERVAL    2000     // 네트워크 등록 확인을 다시 시도하기 전 대기 시간, 단위 ms
#define RETRY_SIM            10       // SIM 카드 확인 최대 재시도 횟수
#define RETRY_REG            45       // 네트워크 등록 확인 최대 재시도 횟수

#endif