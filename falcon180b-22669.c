//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_LENGTH 32 // Maximum length of a binary number string
#define MAX_DEC_LENGTH 12 // Maximum length of a decimal number string

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char* binary) {
    int i = 0;
    while (decimal > 0) {
        binary[i++] = decimal % 2 + '0';
        decimal /= 2;
    }
    binary[i] = '\0';
    reverse(binary);
}

// Function to convert binary to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0, base = 1;
    int i = strlen(binary) - 1;
    while (i >= 0) {
        if (binary[i] == '1') {
            decimal += base;
        }
        base *= 2;
        i--;
    }
    return decimal;
}

// Function to reverse a string
void reverse(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char decimal_str[MAX_DEC_LENGTH];
    char binary_str[MAX_NUM_LENGTH];

    // Get decimal input from user
    printf("Enter a decimal number: ");
    scanf("%s", decimal_str);

    // Convert decimal to binary
    decimal_to_binary(atoi(decimal_str), binary_str);

    // Print binary result
    printf("Binary: %s\n", binary_str);

    // Convert binary to decimal
    int decimal_result = binary_to_decimal(binary_str);

    // Print decimal result
    printf("Decimal: %d\n", decimal_result);

    return 0;
}