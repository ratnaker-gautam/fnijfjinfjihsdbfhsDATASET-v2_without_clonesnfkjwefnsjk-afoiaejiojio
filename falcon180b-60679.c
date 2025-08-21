//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 100

void hex_to_decimal(char* hex, int* decimal) {
    int len = strlen(hex);
    int i;
    int value = 0;
    for (i = 0; i < len; i++) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            value = value * 16 + hex[i] - '0';
        } else if (hex[i] >= 'a' && hex[i] <= 'f') {
            value = value * 16 + hex[i] - 'a' + 10;
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            value = value * 16 + hex[i] - 'A' + 10;
        } else {
            printf("Invalid hexadecimal character: %c\n", hex[i]);
            exit(1);
        }
    }
    *decimal = value;
}

void decimal_to_hex(int decimal, char* hex) {
    char hex_chars[] = "0123456789abcdef";
    int i = 0;
    while (decimal!= 0) {
        hex[i++] = hex_chars[decimal % 16];
        decimal /= 16;
    }
    hex[i] = '\0';
    reverse(hex, i);
}

void reverse(char* str, int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char hex[MAX_HEX_LENGTH];
    int decimal;
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);
    hex_to_decimal(hex, &decimal);
    printf("Decimal equivalent: %d\n", decimal);
    decimal_to_hex(decimal, hex);
    printf("Hexadecimal equivalent: %s\n", hex);
    return 0;
}