//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BINARY_DIGITS 8
#define BINARY_STRING_SIZE 100

int main() {
    int num;
    char binary_string[BINARY_STRING_SIZE];

    // Print the welcome message
    printf("Welcome to the Binary Converter! \n");

    // Ask the user for the number to convert
    printf("Enter a number to convert to binary: ");
    scanf("%d", &num);

    // Convert the number to binary
    convert_to_binary(num, binary_string);

    // Print the binary representation
    printf("The binary representation of %d is: %s\n", num, binary_string);

    // Ask the user if they want to convert back to decimal
    printf("Do you want to convert back to decimal? (y/n): ");
    char input;
    scanf(" %c", &input);

    if (input == 'y') {
        // Convert the binary string back to decimal
        int decimal = parse_binary(binary_string);

        // Print the decimal representation
        printf("The decimal representation of %s is %d\n", binary_string, decimal);
    }

    return 0;
}

// Function to convert a number to binary
void convert_to_binary(int num, char binary_string[]) {
    int i = 0;

    // Loop until the number is 0
    while (num != 0) {
        // Get the last digit of the number
        int digit = num % 2;

        // Add the digit to the binary string
        binary_string[i] = digit + '0';

        // Shift the number to the left
        num /= 2;

        // Increment the index
        i++;
    }
}

// Function to parse a binary string to decimal
int parse_binary(char binary_string[]) {
    int decimal = 0;
    int i = 0;

    // Loop until the end of the binary string
    while (binary_string[i] != '\0') {
        // Get the digit of the binary string
        int digit = binary_string[i] - '0';

        // Add the digit to the decimal representation
        decimal *= 2;
        decimal += digit;

        // Increment the index
        i++;
    }

    return decimal;
}