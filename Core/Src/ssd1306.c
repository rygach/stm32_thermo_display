#include "ssd1306.h"
#include "Font.h"
uint8_t temp[2];

extern I2C_HandleTypeDef ssd1306_I2C;


void write_cmd(uint8_t cmd){
    temp[0] = 0;
    temp[1] = cmd;
    HAL_I2C_Master_Transmit(&ssd1306_I2C, 0x78, temp, 2, HAL_MAX_DELAY);
}

void write_data(uint8_t data){
    temp[0] = 0x40;
    temp[1] = data;
    HAL_I2C_Master_Transmit(&ssd1306_I2C, 0x78, temp, 2, HAL_MAX_DELAY);
}

void init(void){
    write_cmd(0xAE); /*display off*/

    write_cmd(0xD5);
    write_cmd(0x80); /*set osc division*/

    write_cmd(0xA8); /*multiplex ratio*/
    write_cmd(0x1F); /*duty = 1/32*/

    write_cmd(0xD3); /*set display offset*/
    write_cmd(0x00);

    write_cmd(0x40 | 0x00); //set start line

    write_cmd(0x8D); /*set charge pump enable*/
    write_cmd(0x14);

    write_cmd(0x20); //memory mode
    write_cmd(0x00);

    write_cmd(0xA0 | 0x1); //SEGREMAP

    write_cmd(0xC8); /*Com scan direction*/

    write_cmd(0xDA); /*set COM pins*/
    write_cmd(0x02);

    write_cmd(0x81); /*contract control*/
    write_cmd(0xCF);

    write_cmd(0xD9); /*set pre-charge period*/
    write_cmd(0xF1);

    write_cmd(0xDB); /*set vcomh*/
    write_cmd(0x40);

    write_cmd(0xA4); //OLED_DISPLAYALLON_RESUME

    write_cmd(0xA6); /*normal / reverse*/

    write_cmd(0xAF); /*display ON*/
}

void clear_dsp(void){
    for(int i = 0; i <= 512; i++){
        write_data(0x00);
    }
}

void column_addr(uint8_t x, uint8_t x1){
    write_cmd(0x21);
    write_cmd(x);
    write_cmd(x1);
}

void page_addr(uint8_t y, uint8_t y1){
    write_cmd(0x22);
    write_cmd(y);
    write_cmd(y1);
}

void numbers(uint8_t numb, uint8_t x, uint8_t y){
    page_addr(y, 3);
    column_addr(x, 127);
    for(uint8_t i = 0; i < 8; i++){
        write_data(big_numbers[numb * 16 + i]);
    }
    page_addr(y + 1, 3);
    column_addr(x, 127);
    for(uint8_t i = 8; i < 16; i++){
        write_data(big_numbers[numb * 16 + i]);
    }
}