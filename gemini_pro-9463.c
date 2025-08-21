//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Define the checksum algorithm you want to use.
// This example uses the Fletcher-16 algorithm.
uint16_t fletcher16(const uint8_t *data, size_t len) {
    uint16_t sum1 = 0xffff;
    uint16_t sum2 = 0xffff;

    for (size_t i = 0; i < len; i++) {
        sum1 = (sum1 + data[i]) % 0xffff;
        sum2 = (sum2 + sum1) % 0xffff;
    }

    return (sum2 << 8) | sum1;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file.
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Read the file contents into a buffer.
    fseek(fp, 0, SEEK_END);
    size_t len = ftell(fp);
    rewind(fp);
    uint8_t *buffer = malloc(len);
    if (buffer == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }
    fread(buffer, 1, len, fp);

    // Calculate the checksum.
    uint16_t checksum = fletcher16(buffer, len);

    // Print the checksum.
    printf("Checksum: %04x\n", checksum);

    // Free the buffer and close the file.
    free(buffer);
    fclose(fp);

    return EXIT_SUCCESS;
}