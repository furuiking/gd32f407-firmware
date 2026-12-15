#ifndef RS485_CODEC_H
#define RS485_CODEC_H

#include <stdint.h>

/* 只依赖定宽整数，APP、Bootloader 和主机测试分别编译。 */
static uint8_t rs485_hex_value(uint8_t ch)
{
    if((ch >= '0') && (ch <= '9')) return ch - '0';
    if((ch >= 'A') && (ch <= 'F')) return ch - 'A' + 10U;
    if((ch >= 'a') && (ch <= 'f')) return ch - 'a' + 10U;
    return 0xFFU;
}

static char rs485_hex_char(uint8_t val)
{
    val &= 0x0FU;
    return (val < 10U) ? (char)('0' + val) : (char)('A' + val - 10U);
}

/* 允许直接读取中断接收缓冲。失败时 out_len 为零，调用者应丢弃已写入的前缀。 */
static uint8_t rs485_decode_hex(const volatile uint8_t *ascii, uint16_t ascii_len,
                                uint8_t *out, uint16_t out_cap, uint16_t *out_len)
{
    uint16_t i;
    uint16_t count = ascii_len / 2U;
    uint8_t h, l;

    *out_len = 0U;
    if(((ascii_len & 1U) != 0U) || (count > out_cap)) return 0U;
    for(i = 0U; i < count; i++) {
        h = rs485_hex_value(ascii[i * 2U]);
        l = rs485_hex_value(ascii[i * 2U + 1U]);
        if((h > 0x0FU) || (l > 0x0FU)) return 0U;
        out[i] = (uint8_t)((h << 4U) | l);
    }
    *out_len = count;
    return 1U;
}

static uint16_t rs485_crc16_modbus(const uint8_t *data, uint16_t len)
{
    uint16_t crc = 0xFFFFU;
    uint16_t i;
    uint8_t j;

    for(i = 0U; i < len; i++) {
        crc ^= data[i];
        for(j = 0U; j < 8U; j++) {
            if((crc & 0x0001U) != 0U) crc = (crc >> 1U) ^ 0xA001U;
            else crc >>= 1U;
        }
    }
    return crc;
}

#endif
