//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define CHECKSUM_SIZE 4

typedef uint32_t checksum_t;

checksum_t calculate_checksum(const uint8_t *data, size_t len) {
    checksum_t checksum = 0;
    for (size_t i = 0; i < len; i++) {
        checksum += data[i];
    }
    return checksum;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    size_t len = ftell(file);
    fseek(file, 0, SEEK_SET);

    uint8_t *data = malloc(len);
    if (data == NULL) {
        perror("malloc");
        fclose(file);
        return EXIT_FAILURE;
    }

    fread(data, 1, len, file);
    fclose(file);

    checksum_t checksum = calculate_checksum(data, len);
    printf("Checksum: %08x\n", checksum);

    free(data);

    return EXIT_SUCCESS;
}