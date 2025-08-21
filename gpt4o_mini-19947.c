//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

void print_instructions() {
    printf("Welcome to the Hexadecimal Converter!\n");
    printf("This program converts decimal numbers to hexadecimal.\n");
    printf("Input a decimal number (0 to quit):\n");
}

int is_valid_decimal_input(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit(input[i])) {
            return 0; // Invalid input
        }
    }
    return 1; // Valid input
}

void convert_to_hexadecimal(int decimal) {
    char hexadecimal[20];
    int index = 0;
    
    if (decimal == 0) {
        strcpy(hexadecimal, "0");
    } else {
        while (decimal != 0) {
            int remainder = decimal % 16;
            if (remainder < 10) {
                hexadecimal[index++] = '0' + remainder;
            } else {
                hexadecimal[index++] = 'A' + (remainder - 10);
            }
            decimal /= 16;
        }
        hexadecimal[index] = '\0';

        // Reverse the hexadecimal string
        for (int i = 0; i < index / 2; i++) {
            char temp = hexadecimal[i];
            hexadecimal[i] = hexadecimal[index - i - 1];
            hexadecimal[index - i - 1] = temp;
        }
    }

    printf("Hexadecimal: %s\n", hexadecimal);
}

void cleanup() {
    printf("\nThank you for using the Hexadecimal Converter. Goodbye!\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];
    int decimal_number;

    print_instructions();

    while (1) {
        printf("Enter decimal number: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (!is_valid_decimal_input(input)) {
            printf("Invalid input! Please enter a valid decimal number.\n");
            continue;
        }

        decimal_number = atoi(input);
        if (decimal_number == 0) {
            break; // Exit on input 0
        }

        convert_to_hexadecimal(decimal_number);
    }

    cleanup();
    return 0;
}