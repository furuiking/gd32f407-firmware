#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../Common/rs485_codec.h"

static void test_crc(void)
{
    static const uint8_t check[] = "123456789";
    /* docs/protocol.md 中 SET_ID 的线上帧，CRC 字段为大端。 */
    static const uint8_t frame[] = "A5B600080101A102020008F2FEB6A5";
    uint8_t bytes[15];
    uint16_t len;
    assert(rs485_crc16_modbus(check, 0) == 0xFFFF);
    assert(rs485_crc16_modbus(check, 9) == 0x4B37);
    assert(rs485_decode_hex(frame, sizeof(frame) - 1, bytes, sizeof(bytes), &len));
    assert(len == sizeof(bytes));
    assert(bytes[11] == 0xF2 && bytes[12] == 0xFE);
    assert(rs485_crc16_modbus(bytes, len - 4) == 0xF2FE);
}

static void test_hex(void)
{
    uint8_t ascii[512], bytes[256];
    uint16_t i, len;
    for(i = 0; i < 256; i++) {
        ascii[2 * i] = rs485_hex_char(i >> 4);
        ascii[2 * i + 1] = rs485_hex_char(i);
    }
    assert(memcmp(ascii + 510, "FF", 2) == 0);
    assert(rs485_decode_hex(ascii, sizeof(ascii), bytes, sizeof(bytes), &len));
    assert(len == sizeof(bytes));
    for(i = 0; i < len; i++) assert(bytes[i] == i);
    assert(rs485_decode_hex((const uint8_t *)"aB0f", 4, bytes, 2, &len));
    assert(len == 2 && bytes[0] == 0xAB && bytes[1] == 0x0F);
    assert(rs485_decode_hex(ascii, 0, bytes, 0, &len) && len == 0);
}

static void test_invalid_input(void)
{
    uint8_t bytes[2] = {0xAA, 0xBB};
    uint16_t len = 99;
    assert(!rs485_decode_hex((const uint8_t *)"0011", 4, bytes, 1, &len));
    assert(len == 0 && bytes[0] == 0xAA && bytes[1] == 0xBB);
    len = 99;
    assert(!rs485_decode_hex((const uint8_t *)"A5B", 3, bytes, 2, &len));
    assert(len == 0);
    len = 99;
    assert(!rs485_decode_hex((const uint8_t *)"G1", 2, bytes, 2, &len));
    assert(len == 0);
    len = 99;
    assert(!rs485_decode_hex((const uint8_t *)"A50?", 4, bytes, 2, &len));
    assert(len == 0 && bytes[1] == 0xBB);
}

int main(void)
{
    test_crc();
    test_hex();
    test_invalid_input();
    puts("RS485 codec tests passed");
    return 0;
}
