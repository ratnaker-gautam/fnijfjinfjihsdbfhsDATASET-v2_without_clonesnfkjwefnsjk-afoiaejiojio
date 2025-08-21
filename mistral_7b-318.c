//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define BUF_SIZE 1024

void toHex(unsigned char byte) {
    char hex[3] = {0};

    hex[0] = "0123456789ABCDEF"[(byte & 0xF0) >> 4];
    hex[1] = "0123456789ABCDEF"[byte & 0xF];
    printf("%s ", hex);
}

void hexToBin(unsigned char hex) {
    int i;
    char hexDigit = hex;
    unsigned char bin[5] = {0};

    for (i = 0; i < 4; i++) {
        bin[i] = (hexDigit & 0x01) << (4 * i);
        hexDigit >>= 1;
    }

    printf("%d", bin[0] | (bin[1] << 1) | (bin[2] << 2) | (bin[3] << 3) | (bin[4] << 4));
}

int main(int argc, char **argv) {
    unsigned char hex[] = {0x2f, 0x62, 0x69, 0x6e, 0x69, 0x6e, 0x67};
    int i;

    printf("Input in hexadecimal: ");

    for (i = 0; i < sizeof(hex) / sizeof(hex[0]); i++) {
        toHex(hex[i]);
    }

    printf("\n");

    printf("Input in hexadecimal: ");
    for (i = 0; i < sizeof(hex) / sizeof(hex[0]); i++) {
        scanf(" %2hhx", &hex[i]);
    }

    printf("Hexadecimal to binary:\n");

    for (i = 0; i < sizeof(hex) / sizeof(hex[0]); i++) {
        toHex(hex[i]);
        printf(" %c", ' ');
        hexToBin(hex[i]);
        printf(" ");
    }

    printf("\n");

    return 0;
}