//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CRCR 0xEDB88320L
#define CRC1 0x5BD10BD4L
#define CRC2 0xF001F004L
#define CRC3 0x5BD10BD4L
#define CRC4 0xEDB88320L

static inline uint32_t rotl(uint32_t value, int shift) {
    return (value << shift) | (value >> (32 - shift));
}

static inline uint32_t crc32_byte(uint32_t crc, uint8_t byte) {
    uint32_t t;

    t = crc ^ byte;
    t = (t << 8) ^ CRC1;
    t = (t & 0xFFFFFF80) ^ CRC2;
    t = (t << 24) ^ CRC3;
    t = (t & 0xFF000000) ^ CRC4;

    return t;
}

void crc32_buffer(const uint8_t *buffer, size_t length, uint32_t *crc) {
    uint32_t crc_value = *crc;

    while (length--) {
        crc_value = crc32_byte(crc_value, *buffer++);
    }

    *crc = crc_value;
}

int main() {
    const uint8_t test_data[] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99};
    size_t test_data_size = sizeof(test_data);
    uint8_t test_data_copy[sizeof(test_data)];
    uint32_t crc = 0xFFFFFFFF;

    memcpy(test_data_copy, test_data, test_data_size);

    crc32_buffer(test_data, test_data_size, &crc);

    printf("Original data CRC: 0x%08X\n", crc);

    crc32_buffer(test_data_copy, test_data_size, &crc);

    printf("Copied data CRC: 0x%08X\n", crc);

    if (memcmp(test_data, test_data_copy, test_data_size) != 0) {
        printf("Error: Data is corrupted!\n");
    } else {
        printf("Data is intact.\n");
    }

    return 0;
}