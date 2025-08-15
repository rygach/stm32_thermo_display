#ifndef SSD1306_SSD1306_H
#define SSD1306_SSD1306_H
#include <stdint.h>
#include "stm32f1xx_hal.h"

#define ssd1306_I2C         hi2c2

void write_cmd(uint8_t cmd);
void write_data(uint8_t data);
void init(void);
void clear_dsp(void);
void column_addr(uint8_t x, uint8_t x1);
void page_addr(uint8_t y, uint8_t y1);
void numbers(uint8_t numb, uint8_t x, uint8_t y);
#endif //SSD1306_SSD1306_H
