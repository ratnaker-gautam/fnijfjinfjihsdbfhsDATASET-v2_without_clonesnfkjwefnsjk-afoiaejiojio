//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512

// Adler-32 checksum function
uint32_t adler32(const uint8_t *buf, size_t len) {
    uint32_t a = 1, b = 1;
    size_t i;

    for (i = 0; i < len; i++) {
        a = (a + buf[i]) % 65521;
        b = (b + a) % 65521;
    }

    a = (a % 65521) << 16;
    b = b % 65521;

    return b + (a >> 16);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    uint8_t buffer[BLOCK_SIZE];
    uint32_t checksum = 1;

    while (1) {
        size_t bytes_read = fread(buffer, 1, BLOCK_SIZE, file);
        if (feof(file))
            break;

        checksum = adler32(buffer, bytes_read);
    }

    fclose(file);

    printf("Checksum: 0x%08x\n", checksum);

    return 0;
}