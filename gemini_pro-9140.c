//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

typedef struct _checksum_calculator {
    uint32_t sum;
    uint32_t count;
} checksum_calculator;

static void checksum_calculator_init(checksum_calculator *calc) {
    calc->sum = 0;
    calc->count = 0;
}

static void checksum_calculator_add(checksum_calculator *calc, uint32_t value) {
    calc->sum += value;
    calc->count++;
}

static uint32_t checksum_calculator_get_sum(checksum_calculator *calc) {
    return calc->sum;
}

static uint32_t checksum_calculator_get_count(checksum_calculator *calc) {
    return calc->count;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    checksum_calculator calc;
    checksum_calculator_init(&calc);

    uint8_t buffer[4096];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            checksum_calculator_add(&calc, buffer[i]);
        }
    }

    fclose(file);

    printf("Checksum: %u\n", checksum_calculator_get_sum(&calc));
    printf("Count: %u\n", checksum_calculator_get_count(&calc));

    return EXIT_SUCCESS;
}