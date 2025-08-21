//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: invasive
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

u32 dumb_checksum(u8 *data, u32 size) {
    u32 sum = 0;
    for (u32 i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum;
}

u32 xor_checksum(u8 *data, u32 size) {
    u32 sum = 0;
    for (u32 i = 0; i < size; i++) {
        sum ^= data[i];
    }
    return sum;
}

u32 bitmask_checksum(u8 *data, u32 size) {
    u32 sum = 0;
    for (u32 i = 0; i < size; i++) {
        sum = (sum << 1) | (data[i] & 1);
    }
    return sum;
}

u32 crc_checksum(u8 *data, u32 size, u32 poly) {
    u32 crc = 0xffffffff;
    for (u32 i = 0; i < size; i++) {
        crc ^= data[i];
        for (u32 j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ poly;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

u32 crc32_checksum(u8 *data, u32 size) {
    return crc_checksum(data, size, 0x04c11db7);
}

int main() {
    u8 data[] = { 0x01, 0x02, 0x03, 0x04, 0x05 };
    u32 size = sizeof(data);

    u32 dumb_sum = dumb_checksum(data, size);
    u32 xor_sum = xor_checksum(data, size);
    u32 bitmask_sum = bitmask_checksum(data, size);
    u32 crc_sum = crc_checksum(data, size, 0x04c11db7);
    u32 crc32_sum = crc32_checksum(data, size);

    printf("Dumb checksum: %u\n", dumb_sum);
    printf("XOR checksum: %u\n", xor_sum);
    printf("Bitmask checksum: %u\n", bitmask_sum);
    printf("CRC checksum: %u\n", crc_sum);
    printf("CRC32 checksum: %u\n", crc32_sum);

    return 0;
}