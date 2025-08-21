//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to convert hexadecimal to decimal
int hex_to_dec(char* hex) {
    int dec = 0;
    int len = strlen(hex);
    for (int i = 0; i < len; i++) {
        if (isdigit(hex[i])) {
            dec = dec * 16 + (hex[i] - '0');
        }
        else if (isupper(hex[i])) {
            dec = dec * 16 + (hex[i] - 'A' + 10);
        }
        else if (islower(hex[i])) {
            dec = dec * 16 + (hex[i] - 'a' + 10);
        }
        else {
            return -1;
        }
    }
    return dec;
}

// Function to convert decimal to hexadecimal
void dec_to_hex(int dec, char* hex) {
    int len = 0;
    while (dec > 0) {
        int rem = dec % 16;
        if (rem < 10) {
            hex[len++] = rem + '0';
        }
        else {
            hex[len++] = rem - 10 + 'A';
        }
        dec /= 16;
    }
    hex[len] = '\0';
    reverse(hex, len);
}

// Function to reverse a string
void reverse(char* str, int len) {
    char temp;
    for (int i = 0; i < len / 2; i++) {
        temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to check if a string is a valid hexadecimal number
bool is_valid_hex(char* hex) {
    int len = strlen(hex);
    if (len == 0) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!isdigit(hex[i]) &&!isupper(hex[i]) &&!islower(hex[i])) {
            return false;
        }
    }
    return true;
}

int main() {
    char hex[100], dec[100];
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);
    if (!is_valid_hex(hex)) {
        printf("Invalid hexadecimal number\n");
        return 1;
    }
    int dec_num = hex_to_dec(hex);
    dec_to_hex(dec_num, dec);
    printf("Decimal equivalent: %s\n", dec);
    return 0;
}