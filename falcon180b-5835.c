//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int is_valid_hex(char c) {
    if (isdigit(c)) {
        return 1;
    } else if (c >= 'A' && c <= 'F') {
        return 1;
    } else if (c >= 'a' && c <= 'f') {
        return 1;
    }
    return 0;
}

void hex_to_decimal(char *hex, int *decimal) {
    int len = strlen(hex);
    int i = 0;
    int j = 0;
    int value = 0;
    while (i < len) {
        if (is_valid_hex(hex[i])) {
            if (hex[i] >= 'A' && hex[i] <= 'F') {
                value += (hex[i] - 'A' + 10) * pow(16, len - i - 1);
            } else if (hex[i] >= 'a' && hex[i] <= 'f') {
                value += (hex[i] - 'a' + 10) * pow(16, len - i - 1);
            } else {
                value += (hex[i] - '0') * pow(16, len - i - 1);
            }
        } else {
            printf("Invalid hexadecimal character: %c\n", hex[i]);
            exit(1);
        }
        i++;
    }
    *decimal = value;
}

void decimal_to_hex(int decimal, char *hex) {
    int i = 0;
    int j = 0;
    int remainder = 0;
    int base = 16;
    while (decimal!= 0) {
        remainder = decimal % base;
        if (remainder < 10) {
            hex[j] = remainder + '0';
        } else {
            hex[j] = remainder + 'A' - 10;
        }
        decimal /= base;
        j++;
    }
    hex[j] = '\0';
    reverse_string(hex);
}

void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char hex[100];
    int decimal = 0;
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);
    hex_to_decimal(hex, &decimal);
    printf("Decimal equivalent: %d\n", decimal);
    printf("Hexadecimal equivalent: ");
    decimal_to_hex(decimal, hex);
    printf("%s\n", hex);
    return 0;
}