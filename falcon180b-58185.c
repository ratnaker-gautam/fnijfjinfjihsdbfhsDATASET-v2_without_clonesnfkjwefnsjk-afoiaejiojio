//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000 // Maximum size of input binary number
#define MAX_DIGITS 9 // Maximum number of digits in a decimal number

// Function to convert binary to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0;
    int power = 0;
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
void decimal_to_binary(int decimal, char* binary) {
    int i = 0;

    while (decimal > 0) {
        if (decimal % 2 == 1) {
            binary[i] = '1';
        } else {
            binary[i] = '0';
        }
        decimal /= 2;
        i++;
    }

    binary[i] = '\0'; // Add null terminator to end of binary string
}

int main() {
    char binary[MAX_SIZE];
    char decimal[MAX_DIGITS];

    // Prompt user for input binary number
    printf("Enter a binary number: ");
    fgets(binary, MAX_SIZE, stdin);

    // Remove newline character from input string
    binary[strcspn(binary, "\n")] = '\0';

    // Convert binary to decimal
    int decimal_number = binary_to_decimal(binary);

    // Convert decimal to binary
    sprintf(decimal, "%d", decimal_number);

    // Print results
    printf("Decimal: %s\n", decimal);

    return 0;
}