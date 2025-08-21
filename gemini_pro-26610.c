//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

#define PARANOIA_LEVEL 10

static uint32_t crc32_table[256];
static int crc32_table_initialized = 0;

static void init_crc32_table() {
    uint32_t i, j, crc;
    for (i = 0; i < 256; i++) {
        crc = i;
        for (j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xedb88320;
            } else {
                crc >>= 1;
            }
        }
        crc32_table[i] = crc;
    }
    crc32_table_initialized = 1;
}

static uint32_t crc32(const void *buf, size_t size) {
    if (!crc32_table_initialized) {
        init_crc32_table();
    }
    uint32_t crc = 0xffffffff;
    const uint8_t *p = (const uint8_t *)buf;
    for (size_t i = 0; i < size; i++) {
        crc = (crc >> 8) ^ crc32_table[(crc ^ p[i]) & 0xff];
    }
    return crc ^ 0xffffffff;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *f = fopen(argv[1], "rb");
    if (f == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    fseek(f, 0, SEEK_SET);

    void *buf = malloc(size);
    if (buf == NULL) {
        perror("malloc");
        fclose(f);
        return EXIT_FAILURE;
    }

    size_t nread = fread(buf, 1, size, f);
    fclose(f);

    if (nread != size) {
        fprintf(stderr, "fread: unexpected number of bytes read\n");
        free(buf);
        return EXIT_FAILURE;
    }

    uint32_t checksum = crc32(buf, size);
    free(buf);

    for (int i = 0; i < PARANOIA_LEVEL; i++) {
        checksum = crc32(&checksum, sizeof(checksum));
    }

    printf("Checksum: 0x%08x\n", checksum);

    return EXIT_SUCCESS;
}