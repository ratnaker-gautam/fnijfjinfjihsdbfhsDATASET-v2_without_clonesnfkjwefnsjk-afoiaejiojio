//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 50

// Function to convert a single hexadecimal digit to its decimal equivalent
int hex_to_decimal(char c) {
    if (isdigit(c))
        return c - '0';
    else if (isalpha(c))
        return (isupper(c) ? 10 + c - 'A' : 15 + c - 'a');
    else
        return -1; // Invalid character
}

// Function to convert a hexadecimal string to decimal
int hex_string_to_decimal(const char *hex_string) {
    int base = 0;
    int power = 0;

    while (*hex_string != '\0') {
        int digit = hex_to_decimal(*hex_string);

        if (digit == -1) { // Invalid character encountered
            fprintf(stderr, "Invalid hexadecimal character: %c\n", *hex_string);
            return -1;
        }

        base += digit * pow(16, power);
        power++;
        hex_string++;
    }

    return base;
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Convert the hexadecimal string to decimal
    int decimal = hex_string_to_decimal(input);

    // Print the result
    if (decimal == -1) {
        perror("Error converting hexadecimal string to decimal");
    } else {
        printf("The decimal equivalent of the hexadecimal number %s is %d.\n", input, decimal);
    }

    return 0;
}