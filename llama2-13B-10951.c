//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: detailed
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <inttypes.h>

#define BINARY_LEN 32
#define BINARY_CHAR '0'

struct binary_data {
    uint8_t digits[BINARY_LEN];
    size_t len;
};

void binary_to_decimal(struct binary_data *data) {
    size_t i;
    uint64_t sum = 0;

    for (i = 0; i < data->len; i++) {
        sum += (uint64_t)data->digits[i] << (i % 4 * 8);
    }

    printf("%" PRIu64 "\n", sum);
}

void decimal_to_binary(struct binary_data *data) {
    size_t i;
    uint64_t rem = 0;

    for (i = 0; i < data->len; i++) {
        rem = rem * 2;
        if (rem > 1) {
            rem -= 1;
            data->digits[i] = BINARY_CHAR;
        } else {
            data->digits[i] = '0';
        }
    }
}

int main() {
    struct binary_data data = {
        .digits = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80},
        .len = 8,
    };

    binary_to_decimal(&data);

    decimal_to_binary(&data);

    return 0;
}