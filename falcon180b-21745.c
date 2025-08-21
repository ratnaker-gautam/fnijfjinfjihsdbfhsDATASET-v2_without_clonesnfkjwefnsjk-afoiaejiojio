//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert hexadecimal to decimal
int hexToDec(char hex[], int n) {
    int decimal = 0;
    int base = 1;
    int i = 0;
    while (i < n) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            decimal += hex[i] - '0';
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            decimal += hex[i] - 'A' + 10;
        } else if (hex[i] >= 'a' && hex[i] <= 'f') {
            decimal += hex[i] - 'a' + 10;
        }
        base *= 16;
        i++;
    }
    return decimal;
}

// Function to convert decimal to hexadecimal
void decToHex(int decimal, char hex[], int n) {
    char hexChars[] = "0123456789ABCDEF";
    int i = 0;
    while (decimal > 0) {
        int remainder = decimal % 16;
        if (remainder < 10) {
            hex[i] = remainder + '0';
        } else {
            hex[i] = hexChars[remainder - 10];
        }
        decimal /= 16;
        i++;
    }
    hex[i] = '\0';
    reverse(hex, i);
}

// Function to reverse a string
void reverse(char str[], int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to check if input is a valid hexadecimal number
int isValidHex(char hex[], int n) {
    int i = 0;
    while (i < n) {
        if (hex[i] < '0' || hex[i] > '9' && hex[i] < 'A' || hex[i] > 'F' && hex[i] < 'a' || hex[i] > 'f') {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char hex[100];
    int decimal, n;
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);
    n = strlen(hex);
    if (isValidHex(hex, n)) {
        decimal = hexToDec(hex, n);
        printf("Decimal equivalent: %d\n", decimal);
        printf("Hexadecimal equivalent: ");
        decToHex(decimal, hex, n);
        printf("%s\n", hex);
    } else {
        printf("Invalid hexadecimal number!\n");
    }
    return 0;
}