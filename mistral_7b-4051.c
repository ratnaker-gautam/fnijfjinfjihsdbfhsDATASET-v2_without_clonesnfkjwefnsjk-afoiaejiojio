//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEX_CHARS 16
#define MAX_DEC_DIGITS 11

void hexToDec(char *hex, int *dec) {
    int i, j;
    int hexVal[16] = {0};

    for (i = 0; hex[i] != '\0'; i++) {
        if (isxdigit(hex[i])) {
            j = hex[i] > '9' ? (hex[i] & 0x0F) + 10 : hex[i] - '0';
            hexVal[i / 2] += j * (16 >> (i % 2));
        }
    }

    *dec = hexVal[0];
    for (i = 1; i < 4; i++)
        *dec = *dec * 16 + hexVal[i];
}

void decToHex(int dec, char *hex) {
    int i, j;
    char hexChars[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

    hex[0] = hexChars[dec / 16];
    dec %= 16;

    for (i = 1; dec > 0; i++) {
        hex[i] = hexChars[dec % 16];
        dec /= 16;
    }

    reverseString(hex, strlen(hex));
}

void reverseString(char *str, int length) {
    int i, j;
    char temp;

    for (i = 0; i < length / 2; i++) {
        j = length - i - 1;
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main(int argc, char *argv[]) {
    char hexInput[MAX_HEX_CHARS + 1];
    int decimal;
    char hexOutput[MAX_DEC_DIGITS + 1];

    printf("Enter a hexadecimal number: ");
    fgets(hexInput, sizeof(hexInput), stdin);

    hexInput[strcspn(hexInput, "\n")] = '\0';

    hexToDec(hexInput, &decimal);

    printf("The decimal equivalent of %s is: %d\n", hexInput, decimal);

    decToHex(decimal, hexOutput);

    printf("The hexadecimal equivalent of %d is: %s\n", decimal, hexOutput);

    return 0;
}