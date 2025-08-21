//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BUF_SIZE 1024

uint32_t crc32_table[256];

void init_crc32_table() {
    uint32_t polynomial = 0x04C11DB7;
    for (int i = 0; i < 256; i++) {
        uint32_t crc = i;
        for (int j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ polynomial;
            } else {
                crc >>= 1;
            }
        }
        crc32_table[i] = crc;
    }
}

uint32_t crc32(const void *buf, size_t len) {
    uint32_t crc = 0xFFFFFFFF;
    const uint8_t *p = buf;
    for (size_t i = 0; i < len; i++) {
        crc = (crc >> 8) ^ crc32_table[(crc ^ *p++) & 0xFF];
    }
    return ~crc;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    init_crc32_table();

    uint8_t buf[BUF_SIZE];
    size_t len;
    while ((len = fread(buf, 1, BUF_SIZE, fp)) > 0) {
        uint32_t crc = crc32(buf, len);
        printf("%08X\n", crc);
    }

    if (ferror(fp)) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);
    return EXIT_SUCCESS;
}