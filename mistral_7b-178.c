//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 512

// Adler-32 checksum function
uint32_t adler32(const uint8_t *buf, size_t len) {
    uint32_t checksum = 1, sum1 = 1, sum2 = 0;

    while (len--) {
        sum1 = (sum1 + *buf++ + (sum1 & 0xFF00FF00)) & 0xFFFFFFFF;
        sum2 = sum2 + sum1;
        sum1 = (sum1 << 16) & 0xFF00FF00;
    }

    checksum = (sum2 << 16) + sum1;
    checksum += (checksum & 0xFF00FF00) >> 16;

    return checksum;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    uint8_t buffer[BLOCK_SIZE];
    size_t bytes_read;
    uint32_t checksum = 0;
    size_t file_size = 0;

    while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, fp)) > 0) {
        checksum = adler32(buffer, bytes_read);
        file_size += bytes_read;
    }

    if (ferror(fp)) {
        perror("Error reading file");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);

    printf("File size: %lu bytes\n", file_size);
    printf("Checksum: %08x%08x\n", (uint32_t)(checksum >> 16), (uint32_t)(checksum & 0xFFFF));

    return EXIT_SUCCESS;
}