//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char* binary) {
    int i = 0;
    int remainder;
    while (decimal > 0) {
        remainder = decimal % 2;
        binary[i] = remainder + '0';
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse_string(binary);
}

// Function to reverse a string
void reverse_string(char* str) {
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

// Function to convert binary to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0;
    int i = 0;
    while (binary[i]!= '\0') {
        decimal += (binary[i] - '0') * pow(2, strlen(binary) - i - 1);
        i++;
    }
    return decimal;
}

int main() {
    char binary[100];
    int decimal;

    // Get user input for decimal number
    printf("Enter a decimal number: ");
    scanf("%d", &decimal);

    // Convert decimal to binary
    decimal_to_binary(decimal, binary);

    // Print binary equivalent
    printf("Binary equivalent: %s\n", binary);

    // Get user input for binary number
    printf("Enter a binary number: ");
    scanf("%s", binary);

    // Convert binary to decimal
    int binary_decimal = binary_to_decimal(binary);

    // Print decimal equivalent
    printf("Decimal equivalent: %d\n", binary_decimal);

    return 0;
}