//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define CHECKSUM_SIZE 4

void checksum_calculator(uint8_t *buffer, size_t size) {
    uint32_t checksum = 0xFFFFFFFF;
    for (size_t i = 0; i < size; i++) {
        checksum += buffer[i];
    }

    // Bitwise not to invert all bits
    checksum = ~checksum;

    // Extract the first CHECKSUM_SIZE bytes
    uint8_t result[CHECKSUM_SIZE];
    memcpy(result, (void *)&checksum, CHECKSUM_SIZE);

    printf("Post-apocalyptic checksum:\n");
    for (int i = CHECKSUM_SIZE - 1; i >= 0; i--) {
        printf("%02X ", result[i]);
    }
    printf("\n");
}

int main(int argc, char const *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    rewind(file);

    uint8_t *buffer = malloc(size);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return 1;
    }

    size_t read = fread(buffer, 1, size, file);
    if (read != size) {
        perror("Error reading file");
        free(buffer);
        fclose(file);
        return 1;
    }

    checksum_calculator(buffer, size);
    free(buffer);
    fclose(file);

    return 0;
}