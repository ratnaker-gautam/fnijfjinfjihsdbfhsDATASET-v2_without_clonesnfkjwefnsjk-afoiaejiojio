//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: statistical
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

typedef struct {
    uint8_t b[8];
    uint32_t dec;
} binary_decimal;

void binary_to_decimal(binary_decimal *bin) {
    int i, j;
    uint32_t power = 1;

    for (i = 7; i >= 0; i--) {
        if (bin->b[i]) {
            power += (uint32_t) pow(2, (uint32_t) i);
        }
    }

    bin->dec = power;
}

bool is_valid_binary(binary_decimal bin) {
    int i;

    for (i = 0; i < 8; i++) {
        if (bin.b[i] > '1' || bin.b[i] < '0') {
            return false;
        }
    }

    return true;
}

void print_binary(binary_decimal bin) {
    int i;

    for (i = 7; i >= 0; i--) {
        printf("%c", bin.b[i]);
    }

    printf(" ");
    printf("%d\n", bin.dec);
}

int main() {
    binary_decimal bin[10];
    int i;
    char str[10][9];

    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        int j;

        for (j = 0; j < 8; j++) {
            bin[i].b[j] = (char) (rand() % 2 + '0');
        }

        binary_to_decimal(&bin[i]);
        print_binary(bin[i]);
    }

    return 0;
}