//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to convert decimal to binary
void decimalToBinary(int decimal, char binary[MAX_LENGTH]) {
    int i = 0;
    while (decimal > 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[i] = '\0';
    reverse(binary, i);
}

// Function to convert binary to decimal
int binaryToDecimal(char binary[MAX_LENGTH]) {
    int decimal = 0, i = 0;
    while (binary[i]!= '\0') {
        decimal = decimal * 2 + (binary[i] - '0');
        i++;
    }
    return decimal;
}

// Function to reverse a string
void reverse(char str[MAX_LENGTH], int length) {
    char temp[MAX_LENGTH];
    for (int i = 0; i < length / 2; i++) {
        temp[i] = str[length - i - 1];
        temp[length - i - 1] = str[i];
    }
    strcpy(str, temp);
}

int main() {
    char input[MAX_LENGTH];
    char binary[MAX_LENGTH];
    int decimal;

    // Prompt user for input
    printf("Enter a decimal number: ");
    scanf("%s", input);

    // Convert decimal to binary
    decimalToBinary(atoi(input), binary);

    // Convert binary to decimal
    decimal = binaryToDecimal(binary);

    // Print results
    printf("Decimal: %d\n", decimal);
    printf("Binary: %s\n", binary);

    return 0;
}