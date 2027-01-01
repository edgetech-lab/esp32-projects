/* Secret knock box, STM32F411CEU6 (Black Pill). Edge Tech Lab.
   CubeMX: SYS Debug = Serial Wire, PC13 = GPIO_Output, PA0 = GPIO_EXTI0 (falling edge, pull-up, EXTI0 interrupt on),
   PA1 = ADC1_IN1 (sampling time 480 cycles), PB6 = TIM4_CH1 (PWM, prescaler 15, period 19999). Clock: default 16 MHz HSI.
   Sensor: disc with 1M across it, 47k to PA1, 1N4148 from PA1 to 3V3, 1N4148 from GND to PA1. Servo: PB6, 5V, GND. */
#include "main.h"
#include "knock.h"

ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim4;
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM4_Init(void);

/* USER CODE BEGIN 0 */
#define SHUT 1000                       /* servo pulse in microseconds */
#define OPEN 2000
#define SAVE ((const Rhythm *)0x08060000)   /* sector 7, the last 128 KB of the flash */

Rhythm secret = { { 300, 600, 300, 300 }, 4 };   /* first secret: knock knock ... knock knock knock */
volatile uint8_t learn = 0;
uint32_t value;                         /* global, so Live Expressions can show it */

uint32_t readSensor(void) {
  HAL_ADC_Start(&hadc1);
  HAL_ADC_PollForConversion(&hadc1, 10);
  return HAL_ADC_GetValue(&hadc1);
}
void HAL_GPIO_EXTI_Callback(uint16_t pin) { if (pin == GPIO_PIN_0) learn = 1; }

void saveSecret(void) {
  FLASH_EraseInitTypeDef e = { 0 }; uint32_t bad;
  e.TypeErase = FLASH_TYPEERASE_SECTORS; e.Sector = FLASH_SECTOR_7; e.NbSectors = 1; e.VoltageRange = FLASH_VOLTAGE_RANGE_3;
  HAL_FLASH_Unlock();
  if (HAL_FLASHEx_Erase(&e, &bad) == HAL_OK)
    for (uint32_t i = 0; i < sizeof secret; i += 4) HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, 0x08060000 + i, ((uint32_t *)&secret)[i / 4]);
  HAL_FLASH_Lock();
}
/* USER CODE END 0 */

int main(void) {
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  Rhythm r;
  if (SAVE->n >= 1 && SAVE->n <= MAX_GAPS) secret = *SAVE;   /* empty flash reads 0xFFFFFFFF */
  __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, SHUT);
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
  /* USER CODE END 2 */
  while (1) {
    /* USER CODE BEGIN 3 */
    if (learn == 1) { HAL_Delay(600); count = 0; learn = 2; }   /* pressing the button shakes the box too: wait, forget it, then light on */
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, learn ? GPIO_PIN_RESET : GPIO_PIN_SET);   /* the LED is on when the pin is low */
    value = readSensor();
    if (listen(&r, value, HAL_GetTick())) {
      if (learn) {
        if (r.n > 0) { secret = r; saveSecret(); }
        learn = 0;
      } else if (match(&r, &secret)) {
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, OPEN);
        HAL_Delay(5000);
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, SHUT);
        HAL_Delay(500); count = 0;      /* the servo itself shakes the box */
      }
    }
  }
  /* USER CODE END 3 */
}

/* ---- below: what CubeMX writes for you ---- */
void SystemClock_Config(void) {
  RCC_OscInitTypeDef o = { 0 }; RCC_ClkInitTypeDef c = { 0 };
  __HAL_RCC_PWR_CLK_ENABLE();
  o.OscillatorType = RCC_OSCILLATORTYPE_HSI; o.HSIState = RCC_HSI_ON; o.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT; o.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&o) != HAL_OK) Error_Handler();
  c.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  c.SYSCLKSource = RCC_SYSCLKSOURCE_HSI; c.AHBCLKDivider = RCC_SYSCLK_DIV1; c.APB1CLKDivider = RCC_HCLK_DIV1; c.APB2CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&c, FLASH_LATENCY_0) != HAL_OK) Error_Handler();
}
static void MX_ADC1_Init(void) {
  ADC_ChannelConfTypeDef s = { 0 };
  hadc1.Instance = ADC1; hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2; hadc1.Init.Resolution = ADC_RESOLUTION_12B; hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1; hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE; hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START; hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK) Error_Handler();
  s.Channel = ADC_CHANNEL_1; s.Rank = 1; s.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &s) != HAL_OK) Error_Handler();
}
static void MX_TIM4_Init(void) {
  TIM_OC_InitTypeDef s = { 0 };
  htim4.Instance = TIM4; htim4.Init.Prescaler = 15; htim4.Init.CounterMode = TIM_COUNTERMODE_UP; htim4.Init.Period = 19999; htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  if (HAL_TIM_PWM_Init(&htim4) != HAL_OK) Error_Handler();
  s.OCMode = TIM_OCMODE_PWM1; s.Pulse = 0; s.OCPolarity = TIM_OCPOLARITY_HIGH; s.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &s, TIM_CHANNEL_1) != HAL_OK) Error_Handler();
  HAL_TIM_MspPostInit(&htim4);
}
static void MX_GPIO_Init(void) {
  GPIO_InitTypeDef g = { 0 };
  __HAL_RCC_GPIOC_CLK_ENABLE(); __HAL_RCC_GPIOA_CLK_ENABLE(); __HAL_RCC_GPIOB_CLK_ENABLE();
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
  g.Pin = GPIO_PIN_13; g.Mode = GPIO_MODE_OUTPUT_PP; g.Pull = GPIO_NOPULL; g.Speed = GPIO_SPEED_FREQ_LOW; HAL_GPIO_Init(GPIOC, &g);
  g.Pin = GPIO_PIN_0; g.Mode = GPIO_MODE_IT_FALLING; g.Pull = GPIO_PULLUP; HAL_GPIO_Init(GPIOA, &g);
  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0); HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}
void Error_Handler(void) { __disable_irq(); while (1) { } }
