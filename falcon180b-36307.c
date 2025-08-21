//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

// Function to check if a character is a digit
int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

// Function to check if a string is a valid binary number
int is_binary(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        if (!is_digit(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to convert a binary number to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0;
    int power = 0;
    int length = strlen(binary);
    for (int i = length - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }
    return decimal;
}

// Function to convert a decimal number to binary
void decimal_to_binary(int decimal, char* binary) {
    int power = 0;
    int remainder;
    while (decimal > 0) {
        remainder = decimal % 2;
        binary[power++] = remainder + '0';
        decimal /= 2;
    }
    binary[power] = '\0';
    reverse(binary, power);
}

// Function to reverse a string
void reverse(char* str, int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to print a binary number with leading zeroes
void print_binary(char* binary, int length) {
    for (int i = 0; i < length; i++) {
        printf("%c", binary[i]);
    }
}

int main() {
    char binary[MAX_LINE_LENGTH];
    char decimal[MAX_LINE_LENGTH];
    int length;
    int choice;
    int decimal_binary;

    do {
        printf("Enter a binary number (up to %d characters):\n", MAX_LINE_LENGTH - 1);
        fgets(binary, MAX_LINE_LENGTH, stdin);
        length = strlen(binary);
        if (length > 0 && binary[length - 1] == '\n') {
            binary[--length] = '\0';
        }
        if (is_binary(binary)) {
            decimal_binary = binary_to_decimal(binary);
            printf("Decimal equivalent: %d\n", decimal_binary);
            decimal_to_binary(decimal_binary, decimal);
            printf("Binary equivalent: ");
            print_binary(decimal, strlen(decimal));
            printf("\n");
        } else {
            printf("Invalid binary number.\n");
        }
        printf("Convert another binary number? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    return 0;
}