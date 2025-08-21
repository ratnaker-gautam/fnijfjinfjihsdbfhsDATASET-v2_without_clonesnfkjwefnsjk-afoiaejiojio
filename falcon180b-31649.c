//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 100

void hex_to_decimal(char* hex, int* decimal) {
    int len = strlen(hex);
    int digit = 0;
    int power = 1;

    *decimal = 0;

    for (int i = len - 1; i >= 0; i--) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            digit = hex[i] - '0';
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            digit = hex[i] - 'A' + 10;
        } else if (hex[i] >= 'a' && hex[i] <= 'f') {
            digit = hex[i] - 'a' + 10;
        } else {
            printf("Invalid hexadecimal character at position %d\n", i);
            exit(1);
        }

        *decimal += digit * power;
        power *= 16;
    }
}

void decimal_to_hex(int decimal, char* hex) {
    int len = 0;
    int digit;

    do {
        digit = decimal % 16;
        if (digit < 10) {
            hex[len++] = digit + '0';
        } else {
            hex[len++] = digit + 'A' - 10;
        }
        decimal /= 16;
    } while (decimal!= 0);

    hex[len] = '\0';
    reverse(hex, len);
}

void reverse(char* str, int len) {
    char temp;
    int i = 0;
    int j = len - 1;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s [hexadecimal] [decimal]\n", argv[0]);
        return 1;
    }

    char hex[MAX_HEX_LENGTH];
    int decimal;

    strcpy(hex, argv[1]);
    hex_to_decimal(hex, &decimal);
    decimal_to_hex(decimal, hex);

    printf("Hexadecimal: %s\n", hex);
    printf("Decimal: %d\n", decimal);

    return 0;
}