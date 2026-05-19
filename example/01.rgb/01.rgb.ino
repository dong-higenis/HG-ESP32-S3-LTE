#include <Adafruit_NeoPixel.h> // WS2812 RGB LED를 쉽게 제어하기 위한 라이브러리 

/**
*  @brief Build 환경
*  - Library : Adafruit NeoPixel (by Adafruit) "ver 1.15.5"
*  - Board Manager : esp32 (by Espressif Systems) "ver 3.3.8"
*/

/**
 * @brief Pin 번호 정의 (회로도 참조)
 */
#define RGB_WS2812_1 38
#define RGB_WS2812_2 39

/**
 * @brief RGB LED 관련 설정값
 */
#define RGB_BRIGHTNESS        10 // RGB LED 밝기입니다. 숫자가 클수록 밝고, 0이면 꺼집니다.
#define RGB_TASK_PERIOD_MS     1 // RGB LED를 얼마나 자주 갱신할지 정하는 값입니다. 현재 코드는 직접 사용하지 않습니다.
#define RGB_MAXNUM             2 // 사용할 RGB LED의 개수입니다. 여기서는 2개를 사용합니다.

/** 
 * @details Adafruit_NeoPixel 객체를 2개 만듭니다.
 *
 *          첫 번째 RGB LED는 RGB_WS2812_1 핀에 연결되어 있고,
 *          두 번째 RGB LED는 RGB_WS2812_2 핀에 연결되어 있습니다.
 */
static Adafruit_NeoPixel rgbs[RGB_MAXNUM] =
{
  Adafruit_NeoPixel(1, RGB_WS2812_1, NEO_BRG + NEO_KHZ800), // 첫 번째 RGB LED 설정
  Adafruit_NeoPixel(1, RGB_WS2812_2, NEO_BRG + NEO_KHZ800), // 두 번째 RGB LED 설정
};

/**
 * @brief setup() 함수는 보드가 처음 켜질 때 한 번만 실행됩니다.
 */
void setup()
{
  // 1). 컴퓨터와 시리얼 통신을 시작합니다.
  Serial.begin(115200);
  
  // 2). rgbs 배열 안에 들어있는 RGB LED들을 하나씩 꺼내서 초기 설정을 합니다.
  for (Adafruit_NeoPixel& rgb : rgbs)
  {
    rgb.begin();                         // RGB LED 사용을 시작합니다.
    rgb.setBrightness(RGB_BRIGHTNESS);   // RGB LED 밝기를 설정합니다.
  }
}

/**
 * @brief loop() 함수는 보드가 켜져 있는 동안 계속 반복됩니다.
 */
void loop()
{ 
   /*
   * hue는 색깔을 정하는 값입니다.
   * 값이 조금씩 바뀌면 빨강, 초록, 파랑처럼 색이 부드럽게 변합니다.
   *
   * static을 붙이면 loop()가 다시 실행되어도 hue 값이 0으로 돌아가지 않고
   * 이전 값을 기억합니다.
   */
  static uint16_t hue = 0;

  
  // RGB LED 개수만큼 반복합니다.
  for (uint8_t i = 0; i < RGB_MAXNUM; i++)
  {
    /*
     * 각 LED마다 색이 다르게 보이도록 hue 값을 조금 다르게 만듭니다.
     * 32768은 색상 범위의 중간쯤 되는 값이라,
     * 두 LED가 서로 다른 색으로 보이게 해줍니다.
     */
    uint16_t each_hue = hue + (i * 32768);

    /*
     * ColorHSV()는 hue 값을 실제 RGB 색상 값으로 바꿔줍니다.
     * gamma32()는 사람이 보기 더 자연스럽게 색을 보정해줍니다.
     */
    uint32_t color = rgbs[i].gamma32(rgbs[i].ColorHSV(each_hue));
    rgbs[i].setPixelColor(0, color);

    // 실제 색을 적용합니다.
    rgbs[i].show();
  }
  
  // hue 값을 조금 증가시킵니다.
  hue += 100;
}
