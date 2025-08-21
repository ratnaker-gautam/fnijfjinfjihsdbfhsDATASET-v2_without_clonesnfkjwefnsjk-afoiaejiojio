//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024 // Maximum line size for input

// Function to check if a character is a digit
int is_digit(char c) {
    return c >= '0' && c <= '9';
}

// Function to convert binary to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0;
    int power = 0;
    int i = strlen(binary) - 1;

    // Iterate through the binary string from right to left
    while (i >= 0) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
        i--;
    }

    return decimal;
}

// Function to print the ASCII table
void print_ascii_table(int decimal) {
    printf("Decimal: %d\n", decimal);
    printf("ASCII:   ");
    for (int i = 0; i < 8; i++) {
        if ((decimal >> (7 - i)) & 1) {
            printf("1");
        } else {
            printf("0");
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_LINE_SIZE];
    char binary[MAX_LINE_SIZE];
    int decimal;

    // Prompt user for input
    printf("Enter a binary number: ");
    fgets(input, MAX_LINE_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (int i = 0; i < strlen(input); i++) {
        input[i] = toupper(input[i]);
    }

    // Validate input
    if (!is_digit(input[0]) || input[0] == '0' && strlen(input) > 1) {
        printf("Invalid input. Please enter a binary number.\n");
        return 1;
    }

    // Convert binary to decimal
    for (int i = 0; i < strlen(input); i++) {
        if (is_digit(input[i])) {
            binary[i] = input[i];
        } else if (input[i] == 'B') {
            binary[i] = '1';
        } else if (input[i] == 'A') {
            binary[i] = '0';
        } else {
            printf("Invalid input. Please enter a binary number.\n");
            return 1;
        }
    }

    decimal = binary_to_decimal(binary);

    // Print ASCII table
    print_ascii_table(decimal);

    return 0;
}