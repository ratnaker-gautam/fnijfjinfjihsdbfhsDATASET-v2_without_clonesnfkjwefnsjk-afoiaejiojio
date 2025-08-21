//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert hexadecimal to decimal
int hex_to_dec(char hex[100]) {
    int decimal = 0;
    int length = strlen(hex);
    int i = 0;

    // Check if the input string is a valid hexadecimal number
    for (i = 0; i < length; i++) {
        if (!isxdigit(hex[i])) {
            printf("Invalid hexadecimal number\n");
            exit(1);
        }
    }

    // Convert hexadecimal to decimal
    for (i = length - 1; i >= 0; i--) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            decimal += hex[i] - '0';
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            decimal += hex[i] - 'A' + 10;
        }
    }

    return decimal;
}

// Function to convert decimal to hexadecimal
void dec_to_hex(int dec, char hex[100]) {
    int i = 0;
    int remainder;

    // Convert decimal to hexadecimal
    while (dec > 0) {
        remainder = dec % 16;
        if (remainder < 10) {
            hex[i] = remainder + '0';
        } else {
            hex[i] = remainder + 'A' - 10;
        }
        dec /= 16;
        i++;
    }
    hex[i] = '\0';
    reverse(hex);
}

// Function to reverse a string
void reverse(char str[100]) {
    int i, j, temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char hex[100];
    int decimal;

    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);

    // Convert hexadecimal to decimal
    decimal = hex_to_dec(hex);

    // Convert decimal to hexadecimal
    dec_to_hex(decimal, hex);

    printf("Decimal equivalent: %s\n", hex);

    return 0;
}