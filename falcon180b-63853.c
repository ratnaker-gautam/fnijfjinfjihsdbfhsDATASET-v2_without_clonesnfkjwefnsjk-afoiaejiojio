//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 100

int hex_to_dec(char hex[]) {
    int dec = 0, i = 0;
    while (hex[i]) {
        if (isdigit(hex[i])) {
            dec = dec * 16 + hex[i] - '0';
        } else if (isalpha(hex[i])) {
            dec = dec * 16 + hex[i] - 'A' + 10;
        } else {
            printf("Invalid hexadecimal character '%c' at position %d\n", hex[i], i);
            exit(1);
        }
        i++;
    }
    return dec;
}

void dec_to_hex(int dec, char hex[]) {
    char *hex_digits = "0123456789ABCDEF";
    int i = 0;
    while (dec > 0) {
        hex[i++] = hex_digits[dec % 16];
        dec /= 16;
    }
    hex[i] = '\0';
    reverse_string(hex);
}

void reverse_string(char str[]) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i++] = str[j];
        str[j--] = temp;
    }
}

int main() {
    char hex[MAX_LENGTH], dec[MAX_LENGTH];
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);
    int hex_dec = hex_to_dec(hex);
    printf("Decimal equivalent: ");
    dec_to_hex(hex_dec, dec);
    printf("%s\n", dec);
    return 0;
}