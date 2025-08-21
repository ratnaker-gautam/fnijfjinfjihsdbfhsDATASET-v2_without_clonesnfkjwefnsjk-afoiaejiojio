//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

// Function to convert decimal to hexadecimal
void decimal_to_hexadecimal(int decimal, char* hexadecimal) {
    char hex_digits[] = "0123456789ABCDEF";
    char* hex = hexadecimal;
    int i = 0;
    while (decimal!= 0) {
        int remainder = decimal % 16;
        if (remainder < 10) {
            *hex++ = remainder + '0';
        } else {
            *hex++ = remainder + 'A' - 10;
        }
        decimal /= 16;
        i++;
    }
    if (i == 0) {
        *hex = '0';
    }
    *hex = '\0';
    reverse(hexadecimal);
}

// Function to convert hexadecimal to decimal
int hexadecimal_to_decimal(char* hexadecimal) {
    int decimal = 0;
    int power = 0;
    while (*hexadecimal!= '\0') {
        if (isdigit(*hexadecimal)) {
            decimal += (*hexadecimal - '0') * pow(16, power);
        } else if (isupper(*hexadecimal)) {
            decimal += (*hexadecimal - 'A' + 10) * pow(16, power);
        } else {
            decimal += (*hexadecimal - 'a' + 10) * pow(16, power);
        }
        power++;
        hexadecimal++;
    }
    return decimal;
}

// Function to reverse a string
void reverse(char* str) {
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
    char hexadecimal[100];
    int decimal;
    char choice;
    do {
        printf("Enter a decimal number: ");
        scanf("%d", &decimal);
        decimal_to_hexadecimal(decimal, hexadecimal);
        printf("Hexadecimal: %s\n", hexadecimal);
        printf("Enter 'y' to convert another decimal number or 'n' to exit: ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');
    return 0;
}