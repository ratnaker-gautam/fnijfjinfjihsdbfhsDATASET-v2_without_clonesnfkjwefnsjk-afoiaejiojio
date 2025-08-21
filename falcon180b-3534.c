//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

// Function to convert binary to decimal
int binary_to_decimal(char binary_str[]) {
    int decimal = 0;
    int i = 0;

    // Iterate through the binary string
    while (binary_str[i]!= '\0') {
        // Convert the character to its decimal equivalent
        int digit = binary_str[i] - '0';

        // Calculate the decimal value
        decimal = decimal * 2 + digit;

        // Move to the next character
        i++;
    }

    return decimal;
}

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char binary_str[]) {
    int i = 0;

    // Iterate through the binary string
    while (decimal > 0) {
        // Calculate the remainder when dividing by 2
        int remainder = decimal % 2;

        // Add the remainder to the binary string
        binary_str[i] = remainder + '0';

        // Divide the decimal by 2
        decimal /= 2;

        // Move to the next character
        i++;
    }

    // Add the null terminator to the end of the binary string
    binary_str[i] = '\0';
}

int main() {
    char input_str[MAX_LINE_LENGTH];
    char binary_str[MAX_LINE_LENGTH];

    // Prompt the user for input
    printf("Enter a decimal number: ");

    // Read the input string
    fgets(input_str, MAX_LINE_LENGTH, stdin);

    // Convert the input string to lowercase
    for (int i = 0; input_str[i]!= '\0'; i++) {
        input_str[i] = tolower(input_str[i]);
    }

    // Convert the input string to binary
    int decimal = atoi(input_str);
    decimal_to_binary(decimal, binary_str);

    // Print the binary string
    printf("The binary representation of %d is %s\n", decimal, binary_str);

    return 0;
}