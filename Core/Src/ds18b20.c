#include "ds18b20.h"

float DS18B20_ReadTemperature(OneWire_t* ow)
{
    uint8_t temp_lsb, temp_msb;
    int16_t temp_raw;

    if (!OneWire_Reset(ow))
        return -1000.0;

    OneWire_WriteByte(ow, 0xCC); // Skip ROM
    OneWire_WriteByte(ow, 0x44); // Convert T
    HAL_Delay(750);              // Wait for conversion

    if (!OneWire_Reset(ow))
        return -1000.0;

    OneWire_WriteByte(ow, 0xCC); // Skip ROM
    OneWire_WriteByte(ow, 0xBE); // Read Scratchpad

    temp_lsb = OneWire_ReadByte(ow);
    temp_msb = OneWire_ReadByte(ow);

    temp_raw = (temp_msb << 8) | temp_lsb;

    return (float)temp_raw / 16.0;
}
