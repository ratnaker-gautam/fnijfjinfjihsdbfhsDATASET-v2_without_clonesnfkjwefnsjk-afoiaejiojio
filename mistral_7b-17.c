//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: accurate
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 1024

void checksum(const uint8_t *data, size_t size, uint32_t *sum) {
    for (size_t i = 0; i < size; i++) {
        *sum += data[i];
    }
}

int main(void) {
    const char *filename = "test.bin";
    FILE *fp;
    uint8_t buffer[BLOCK_SIZE];
    uint32_t sum = 0;
    size_t bytes_read;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, fp)) > 0) {
        checksum(buffer, bytes_read, &sum);
    }

    fclose(fp);

    printf("Checksum: 0x%x\n", sum);

    return 0;
}

#define SWAP16(x) (((x) & 0x00ff) << 8 | ((x) >> 8))
#define SWAP32(x) (SWAP16(SWAP16(x)) << 16)

void checksum_file(const char *filename, uint32_t *sum) {
    FILE *fp;
    uint8_t buffer[BLOCK_SIZE];
    size_t bytes_read;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        *sum = 0xFFFFFFFF;
        return;
    }

    *sum = 0;

    while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, fp)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            *sum += buffer[i];
        }
    }

    fclose(fp);

    // swap bytes for little-endian systems
#if __BYTE_ORDER == __LITTLE_ENDIAN
    *sum = SWAP32(*sum);
#endif

    printf("Checksum: 0x%x\n", *sum);
}