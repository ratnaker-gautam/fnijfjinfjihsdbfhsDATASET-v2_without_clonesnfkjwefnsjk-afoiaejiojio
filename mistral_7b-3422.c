//MISTRAL-7B DATASET v1.0 Category: QR code generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define QR_SIZE 15
#define NUM_MODULES (QR_SIZE * QR_SIZE)
#define BITS_PER_MODULE 8
#define MODULE_SIZE (QR_SIZE / 3)

typedef struct {
    bool is_dark;
    int x, y;
} module;

void qr_error(const char* msg) {
    printf("Error: %s\n", msg);
    exit(EXIT_FAILURE);
}

bool is_power_of_two(int n) {
    if (n <= 0) return false;
    int exp = 0;
    for (; (1 << exp) < n; exp++);
    return n == (1 << exp);
}

void qr_code_init(module* data, int level) {
    if (!is_power_of_two(level)) qr_error("Level must be a power of 2.");

    int i, j, error_correction_level = level / 2;
    memset(data, 0, sizeof(module) * NUM_MODULES);

    for (i = 0; i < NUM_MODULES; i++) {
        data[i].x = i % QR_SIZE;
        data[i].y = i / QR_SIZE;

        if ((i < NUM_MODULES / 2) ||
            (i >= NUM_MODULES - NUM_MODULES / 2 && error_correction_level > 0))
            data[i].is_dark = true;
    }
}

void qr_code_encode(module* data, const char* str, int length) {
    int i, j, bit_count = 0, module_index;

    for (i = 0; i < length; i++) {
        for (j = 0; j < 8; j++) {
            if (str[i] & (1 << (7 - j))) {
                if (bit_count % 2 == 0) {
                    module_index = (data[i / 2].x + i % 2) + QR_SIZE * (i / 2);
                    data[module_index].is_dark = !data[module_index].is_dark;
                }
                bit_count++;
            }
        }
    }
}

void qr_code_print(const module* data) {
    int i, j;

    for (i = 0; i < QR_SIZE; i++) {
        for (j = 0; j < QR_SIZE; j++) {
            printf(data[i * QR_SIZE + j].is_dark ? "\u2588" : "\u2591");
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));

    int level = 4, length = 32;
    module* data = calloc(NUM_MODULES, sizeof(module));

    if (!data) qr_error("Failed to allocate memory for data.");

    qr_code_init(data, level);
    char str[length + 1];
    str[length] = '\0';

    for (int i = 0; i < length; i++) str[i] = 'A' + rand() % 26;

    qr_code_encode(data, str, length);
    qr_code_print(data);

    free(data);
    return EXIT_SUCCESS;
}