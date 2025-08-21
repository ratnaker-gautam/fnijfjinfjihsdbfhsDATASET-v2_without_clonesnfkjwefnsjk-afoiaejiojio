//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define HEX_TO_DEC_TABLE_SIZE 256

unsigned char hex_to_dec_table[HEX_TO_DEC_TABLE_SIZE];

void init_hex_to_dec_table(void) {
    int i;

    for (i = 0; i < HEX_TO_DEC_TABLE_SIZE; i++) {
        if (isxdigit((char)i)) {
            hex_to_dec_table[i] = i - '0';
            if (isdigit((char)i)) continue;
            hex_to_dec_table[i] = i - ('A' - 10);
        } else {
            hex_to_dec_table[i] = i;
        }
    }
}

unsigned int hex_to_dec(const unsigned char *hex) {
    unsigned int decimal = 0;
    unsigned char *p = hex;

    while (*p) {
        decimal *= 16;
        decimal += hex_to_dec_table[*p++];
    }

    return decimal;
}

void dec_to_hex(unsigned int decimal, unsigned char *hex) {
    static const unsigned char hex_digits[] = "0123456789ABCDEF";
    unsigned char *p = hex;

    do {
        *p++ = hex_digits[decimal % 16];
        decimal /= 16;
    } while (decimal);

    *p = '\0';

    while (p > hex) {
        *--p = *(--p + 1);
    }
}

void print_hex(unsigned int decimal) {
    unsigned char hex[16];

    dec_to_hex(decimal, hex);

    printf("%s\n", hex);
}

void print_dec(unsigned int decimal) {
    printf("%u\n", decimal);
}

int main(void) {
    unsigned int decimal = 0;
    unsigned char hex[17] = {0};

    init_hex_to_dec_table();

    printf("Enter a hexadecimal number (up to 15 digits): ");
    fgets(hex, sizeof(hex), stdin);

    decimal = hex_to_dec(hex);
    print_dec(decimal);

    printf("Enter a decimal number: ");
    scanf("%u", &decimal);

    dec_to_hex(decimal, hex);
    print_hex(decimal);

    return 0;
}