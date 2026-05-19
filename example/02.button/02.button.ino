
/**
*  @brief Build 환경
*  - Board Manager : esp32 (by Espressif Systems) "ver 3.3.8"
*/

/**
 * @brief Pin 번호 정의 (회로도 참조)
 */
#define BUTTON_PIN   15

/**
 * @brief Button의 상태 기계 구성
 */
typedef enum
{
  IDLE,      // 버튼을 기다리는 상태
  DEBOUNCE, // 버튼 눌림이 진짜인지 확인하는 상태
  PRESSED,  // 버튼이 눌린 상태
  RELEASED  // 버튼이 떼어진 상태
} ButtonState_t;

void setup()
{
  Serial.begin(115200);              // 시리얼 통신 시작
  pinMode(BUTTON_PIN, INPUT_PULLUP); // 버튼 핀을 풀업 입력으로 설정
}

void loop()
{
  static ButtonState_t state = IDLE; // 현재 버튼 상태 저장
  static uint32_t pre_time = 0;      // 이전 시간 저장

  bool is_pressed = digitalRead(BUTTON_PIN) == LOW; // 버튼이 눌렸는지 확인

  switch (state)
  {
    case IDLE:
      if (is_pressed)        // 버튼이 눌렸다면
      {
        pre_time = millis(); // 현재 시간 저장
        state = DEBOUNCE;   // 디바운스 확인 상태로 이동
      }
      break;

    case DEBOUNCE:
      if (millis() - pre_time >= 20) // 20ms가 지났다면
      {
        if (is_pressed)              // 아직도 눌려 있다면
        {
          Serial.println("pressed"); // 눌림 출력
          state = PRESSED;           // 눌린 상태로 이동
        }
        else                         // 눌림이 아니었다면
        {
          state = IDLE;              // 대기 상태로 복귀
        }
      }
      break;

    case PRESSED:
      if (!is_pressed)       // 버튼이 떼어졌다면
      {
        pre_time = millis(); // 현재 시간 저장
        state = RELEASED;   // 떼어짐 확인 상태로 이동
      }
      break;

    case RELEASED:
      if (millis() - pre_time >= 20) // 20ms가 지났다면
      {
        if (!is_pressed)             // 아직도 떼어진 상태라면
        {
          Serial.println("released");// 떼어짐 출력
          state = IDLE;              // 대기 상태로 복귀
        }
        else                         // 다시 눌린 상태라면
        {
          state = PRESSED;           // 눌린 상태로 복귀
        }
      }
      break;
  }
}