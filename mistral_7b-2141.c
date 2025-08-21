//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: Cryptic
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct BIN_STR {
    uint8_t bin[32];
    size_t len;
} BIN_STR;

void itob(uint8_t inbyte, BIN_STR *bin_str, size_t *index) {
    for (int i = 7; i >= 0; i--) {
        bin_str->bin[*index] = inbyte & (1 << i) ? '1' : '0';
        (*index)++;
        inbyte = inbyte << 1;
    }
}

void bin_to_decimal(BIN_STR bin_str, uint32_t *decimal) {
    uint32_t num = 0;
    size_t i = 0;
    for (; i < bin_str.len; i++) {
        if (bin_str.bin[i] == '1') num += (1 << (7 - i));
    }
    *decimal = num;
}

void bin_input(BIN_STR *bin_str) {
    char bin_input[128];
    size_t index = 0, len = 0;

    printf("Enter binary number: ");
    fgets(bin_input, sizeof(bin_input), stdin);
    strtok(bin_input, "\n");

    while (bin_input[len] != '\0') {
        if (isdigit(bin_input[len]) || bin_input[len] == '.' || bin_input[len] == '1' || bin_input[len] == '0') {
            bin_str->bin[index] = bin_input[len] == '1' ? (uint8_t)1 : (uint8_t)0;
            index++;
        }
        len++;
    }

    bin_str->len = index;
}

int main(int argc, char *argv[]) {
    BIN_STR bin_num;
    uint32_t decimal;

    bin_input(&bin_num);

    printf("Binary number: ");
    for (size_t i = 0; i < bin_num.len; i++) printf("%c", bin_num.bin[i]);
    printf("\n");

    bin_to_decimal(bin_num, &decimal);
    printf("Decimal number: %d\n", decimal);

    return EXIT_SUCCESS;
}