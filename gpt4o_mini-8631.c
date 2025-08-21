//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 20

// Function to check if the input is a valid decimal number
int is_valid_decimal(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit(input[i])) return 0; // Not a digit
    }
    return 1;
}

// Function to convert decimal to hexadecimal
void decimal_to_hexadecimal(int decimal) {
    printf("Hexadecimal: %X\n", decimal);
}

// Function to check if the input is a valid hexadecimal number
int is_valid_hexadecimal(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isxdigit(input[i])) return 0; // Not a valid hex digit
    }
    return 1;
}

// Function to convert hexadecimal to decimal
void hexadecimal_to_decimal(const char *hex) {
    long decimal = strtol(hex, NULL, 16);
    printf("Decimal: %ld\n", decimal);
}

// Function to display menu options
void display_menu() {
    printf("Welcome to the Hexadecimal Converter!\n");
    printf("1. Convert Decimal to Hexadecimal\n");
    printf("2. Convert Hexadecimal to Decimal\n");
    printf("3. Exit\n");
    printf("Please choose an option (1-3): ");
}

// Main function
int main() {
    int choice;
    char input[MAX_INPUT_SIZE];

    while (1) {
        display_menu();
        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        if (choice == 1) {
            // Decimal to Hex
            printf("Enter a decimal number: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline character

            if (is_valid_decimal(input)) {
                int decimal = atoi(input);
                decimal_to_hexadecimal(decimal);
            } else {
                printf("Invalid input! Please enter a valid decimal number.\n");
            }
        } else if (choice == 2) {
            // Hex to Decimal
            printf("Enter a hexadecimal number: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline character

            if (is_valid_hexadecimal(input)) {
                hexadecimal_to_decimal(input);
            } else {
                printf("Invalid input! Please enter a valid hexadecimal number.\n");
            }
        } else if (choice == 3) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice! Please select option 1, 2 or 3.\n");
        }
    }

    return 0;
}