#include "onewire.h"
#include "stm32f1xx_hal.h"
#include "main.h"

static void delay_us(uint16_t us)
{
  uint32_t start = DWT->CYCCNT;
  us *= (HAL_RCC_GetHCLKFreq() / 1000000);
  while ((DWT->CYCCNT - start) < us);
}

void OneWire_Init(OneWire_t* ow, GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
  ow->GPIOx = GPIOx;
  ow->GPIO_Pin = GPIO_Pin;

  // Включаем DWT (Cycle Counter) для задержек в мкс
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

uint8_t OneWire_Reset(OneWire_t* ow)
{
  uint8_t response = 0;

  HAL_GPIO_WritePin(ow->GPIOx, ow->GPIO_Pin, GPIO_PIN_RESET);
  GPIO_InitTypeDef GPIO_InitStruct = {
    .Pin = ow->GPIO_Pin,
    .Mode = GPIO_MODE_OUTPUT_PP,
    .Pull = GPIO_NOPULL,
    .Speed = GPIO_SPEED_FREQ_HIGH
  };
  HAL_GPIO_Init(ow->GPIOx, &GPIO_InitStruct);

  delay_us(480);

  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  HAL_GPIO_Init(ow->GPIOx, &GPIO_InitStruct);

  delay_us(70);
  response = HAL_GPIO_ReadPin(ow->GPIOx, ow->GPIO_Pin);
  delay_us(410);

  return !response;
}

void OneWire_WriteBit(OneWire_t* ow, uint8_t bit)
{
  GPIO_InitTypeDef GPIO_InitStruct = {
    .Pin = ow->GPIO_Pin,
    .Mode = GPIO_MODE_OUTPUT_PP,
    .Pull = GPIO_NOPULL,
    .Speed = GPIO_SPEED_FREQ_HIGH
  };
  HAL_GPIO_Init(ow->GPIOx, &GPIO_InitStruct);

  HAL_GPIO_WritePin(ow->GPIOx, ow->GPIO_Pin, GPIO_PIN_RESET);
  delay_us(bit ? 1 : 60);

  HAL_GPIO_WritePin(ow->GPIOx, ow->GPIO_Pin, GPIO_PIN_SET);
  delay_us(bit ? 60 : 1);
}

uint8_t OneWire_ReadBit(OneWire_t* ow)
{
  uint8_t bit = 0;

  GPIO_InitTypeDef GPIO_InitStruct = {
    .Pin = ow->GPIO_Pin,
    .Mode = GPIO_MODE_OUTPUT_PP,
    .Pull = GPIO_NOPULL,
    .Speed = GPIO_SPEED_FREQ_HIGH
  };
  HAL_GPIO_Init(ow->GPIOx, &GPIO_InitStruct);

  HAL_GPIO_WritePin(ow->GPIOx, ow->GPIO_Pin, GPIO_PIN_RESET);
  delay_us(2);

  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  HAL_GPIO_Init(ow->GPIOx, &GPIO_InitStruct);

  delay_us(10);
  bit = HAL_GPIO_ReadPin(ow->GPIOx, ow->GPIO_Pin);
  delay_us(50);

  return bit;
}

void OneWire_WriteByte(OneWire_t* ow, uint8_t byte)
{
  for (uint8_t i = 0; i < 8; i++) {
    OneWire_WriteBit(ow, byte & (1 << i));
  }
}

uint8_t OneWire_ReadByte(OneWire_t* ow)
{
  uint8_t byte = 0;
  for (uint8_t i = 0; i < 8; i++) {
    if (OneWire_ReadBit(ow)) {
      byte |= (1 << i);
    }
  }
  return byte;
}