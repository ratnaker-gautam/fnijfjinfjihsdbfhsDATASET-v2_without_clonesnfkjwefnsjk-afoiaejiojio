//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEX_LEN 100
#define HEX_DIGITS "0123456789ABCDEF"

void hex_to_decimal(char *hex, int *decimal) {
    int i = strlen(hex) - 1;
    int j = 0;
    int value = 0;
    while (i >= 0) {
        if (isxdigit(hex[i])) {
            if (hex[i] >= '0' && hex[i] <= '9') {
                value += hex[i] - '0';
            } else {
                value += hex[i] - 'A' + 10;
            }
        } else {
            printf("Invalid hexadecimal character: %c\n", hex[i]);
            exit(1);
        }
        i--;
        j++;
    }
    *decimal = value;
}

void decimal_to_hex(int decimal, char *hex) {
    int i = 0;
    while (decimal > 0) {
        hex[i++] = HEX_DIGITS[decimal % 16];
        decimal /= 16;
    }
    hex[i] = '\0';
    reverse_string(hex);
}

void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char hex[MAX_HEX_LEN];
    int decimal;
    int i = 0;
    int j = 0;
    int len = 0;
    printf("Enter a hexadecimal number: ");
    while ((hex[i] = getchar())!= '\n') {
        if (isxdigit(hex[i])) {
            if (len >= MAX_HEX_LEN) {
                printf("Hexadecimal number too long\n");
                exit(1);
            }
            hex[i] = toupper(hex[i]);
            hex[len++] = hex[i];
        } else {
            printf("Invalid hexadecimal character: %c\n", hex[i]);
            exit(1);
        }
        i++;
    }
    hex[len] = '\0';
    hex_to_decimal(hex, &decimal);
    printf("Decimal equivalent: %d\n", decimal);
    sprintf(hex, "%X", decimal);
    printf("Hexadecimal equivalent: %s\n", hex);
    return 0;
}