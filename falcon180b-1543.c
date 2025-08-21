//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Function to convert a binary string to decimal
int binaryToDecimal(char *binary) {
    int decimal = 0;
    int length = strlen(binary);
    for (int i = 0; i < length; i++) {
        if (*(binary + i) == '1') {
            decimal += pow(2, length - i - 1);
        }
    }
    return decimal;
}

// Function to convert a decimal number to binary
void decimalToBinary(int decimal, char *binary) {
    int length = 0;
    while (decimal > 0) {
        if (decimal % 2 == 0) {
            *(binary + length) = '0';
        } else {
            *(binary + length) = '1';
        }
        length++;
        decimal /= 2;
    }
    *(binary + length) = '\0';
    reverse(binary, length);
}

// Function to reverse a string
void reverse(char *str, int length) {
    for (int i = 0; i < length / 2; i++) {
        char temp = *(str + i);
        *(str + i) = *(str + length - i - 1);
        *(str + length - i - 1) = temp;
    }
}

// Function to perform bitwise operations
void bitwiseOperations(int num1, int num2, char operation) {
    int result;
    switch (operation) {
        case '&':
            result = num1 & num2;
            break;
        case '|':
            result = num1 | num2;
            break;
        case '^':
            result = num1 ^ num2;
            break;
        case '~':
            result = ~num1;
            break;
        case '<<':
            result = num1 << num2;
            break;
        case '>>':
            result = num1 >> num2;
            break;
    }
    printf("Result: %d\n", result);
}

// Main function
int main() {
    char binary1[100], binary2[100], operation;
    int decimal1, decimal2;

    // Get binary numbers from user input
    printf("Enter binary number 1: ");
    scanf("%s", binary1);
    printf("Enter binary number 2: ");
    scanf("%s", binary2);

    // Convert binary numbers to decimal
    decimal1 = binaryToDecimal(binary1);
    decimal2 = binaryToDecimal(binary2);

    // Get bitwise operation from user input
    printf("Enter bitwise operation (+, -, *, /): ");
    scanf(" %c", &operation);

    // Perform bitwise operation and display result
    bitwiseOperations(decimal1, decimal2, operation);

    return 0;
}