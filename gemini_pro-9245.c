//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint64_t checksum_t;

checksum_t calculate_checksum(const uint8_t* data, size_t size) {
    checksum_t result = 0;
    for (size_t i = 0; i < size; i++) {
        result += data[i];
    }
    return result;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fseek(file, 0, SEEK_SET);

    uint8_t* data = malloc(size);
    if (data == NULL) {
        perror("Error allocating memory");
        fclose(file);
        return 1;
    }

    if (fread(data, 1, size, file) != size) {
        perror("Error reading file");
        fclose(file);
        free(data);
        return 1;
    }

    fclose(file);

    checksum_t checksum = calculate_checksum(data, size);

    printf("Checksum for %s: %llu\n", argv[1], checksum);

    free(data);

    return 0;
}