//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 100
#define MAX_DECIMAL_LENGTH 33

void hexadecimal_to_decimal(char* hex, char* decimal) {
    int len = strlen(hex);
    int decimal_len = 0;
    int i = 0;
    while (i < len) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            decimal[decimal_len] = hex[i];
            decimal_len++;
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            decimal[decimal_len] = hex[i] - 'A' + 10;
            decimal_len++;
        } else if (hex[i] >= 'a' && hex[i] <= 'f') {
            decimal[decimal_len] = hex[i] - 'a' + 10;
            decimal_len++;
        } else {
            printf("Invalid hexadecimal character: %c\n", hex[i]);
            exit(1);
        }
        i++;
    }
    decimal[decimal_len] = '\0';
}

void decimal_to_hexadecimal(int decimal, char* hex) {
    int len = 0;
    while (decimal > 0) {
        int rem = decimal % 16;
        if (rem < 10) {
            hex[len] = rem + '0';
        } else {
            hex[len] = rem - 10 + 'A';
        }
        len++;
        decimal /= 16;
    }
    hex[len] = '\0';
    reverse(hex, len);
}

void reverse(char* str, int len) {
    char temp;
    for (int i = 0; i < len / 2; i++) {
        temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int main() {
    char hex[MAX_HEX_LENGTH];
    char decimal[MAX_DECIMAL_LENGTH];
    int decimal_int;
    int choice;
    do {
        printf("Enter a hexadecimal number: ");
        scanf("%s", hex);
        decimal_to_hexadecimal(0, decimal);
        hexadecimal_to_decimal(hex, decimal);
        printf("The decimal equivalent of %s is %s\n", hex, decimal);
        printf("Enter 1 to convert another hexadecimal number or enter any other key to exit: ");
        scanf("%d", &choice);
    } while (choice == 1);
    return 0;
}