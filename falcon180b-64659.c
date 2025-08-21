//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_SIZE 1000

// Function to check if the input string is a valid binary number
int isValidBinary(char *binary) {
    int i = 0;
    while (binary[i]) {
        if (binary[i]!= '0' && binary[i]!= '1') {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to convert binary to decimal
int binaryToDecimal(char *binary) {
    int decimal = 0, power = 0;
    int i = strlen(binary) - 1;
    while (i >= 0) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
        i--;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char *binary) {
    int i = 0;
    while (decimal > 0) {
        int remainder = decimal % 2;
        binary[i] = remainder + '0';
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary, strlen(binary));
}

// Function to reverse a string
void reverse(char *str, int length) {
    char *start = str;
    char *end = str + length - 1;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

// Main function
int main() {
    char binary[MAX_NUM_SIZE];
    int decimal;

    // Get binary input from user
    printf("Enter a binary number: ");
    scanf("%s", binary);

    // Check if input is valid binary
    if (!isValidBinary(binary)) {
        printf("Invalid binary number.\n");
        return 1;
    }

    // Convert binary to decimal
    decimal = binaryToDecimal(binary);

    // Convert decimal to binary
    char decimalBinary[MAX_NUM_SIZE];
    sprintf(decimalBinary, "%d", decimal);
    decimalToBinary(decimal, binary);

    // Print results
    printf("Binary: %s\n", binary);
    printf("Decimal: %s\n", decimalBinary);

    return 0;
}