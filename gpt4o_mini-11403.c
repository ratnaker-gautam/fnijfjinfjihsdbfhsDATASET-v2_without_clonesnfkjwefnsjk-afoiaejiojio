//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void decimalToHexadecimal(int decimal);
void printInstructions();
int isValidInteger(const char *str);

int main() {
    int decimalNumber;
    char input[20];

    printInstructions();

    while (1) {
        printf("Enter a decimal number (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Check if the user wants to exit
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the Hexadecimal Converter. Goodbye!\n");
            break;
        }

        // Validate if the input is an integer
        if (isValidInteger(input)) {
            decimalNumber = atoi(input);
            printf("Converting %d to hexadecimal...\n", decimalNumber);
            decimalToHexadecimal(decimalNumber);
        } else {
            printf("Invalid input! Please enter a valid decimal number.\n");
        }
    }

    return 0;
}

void decimalToHexadecimal(int decimal) {
    // Buffer to hold hexadecimal representation
    char hex[20];
    int index = 0;

    // Edge case for zero
    if (decimal == 0) {
        printf("Hexadecimal: 0x0\n");
        return;
    }

    // Convert to hexadecimal by repeatedly dividing by 16
    while (decimal > 0) {
        int remainder = decimal % 16;
        if (remainder < 10) {
            hex[index++] = '0' + remainder; // Convert to character
        } else {
            hex[index++] = 'A' + (remainder - 10); // Convert to A-F
        }
        decimal /= 16;
    }

    // Print hexadecimal result in reverse order
    printf("Hexadecimal: 0x");
    for (int i = index - 1; i >= 0; i--) {
        putchar(hex[i]);
    }
    putchar('\n');
}

void printInstructions() {
    printf("Welcome to the Hexadecimal Converter!\n");
    printf("This program converts decimal numbers to their hexadecimal equivalent.\n");
    printf("You can type 'exit' anytime to quit the program.\n");
    printf("Please enter a decimal number when prompted.\n\n");
}

int isValidInteger(const char *str) {
    // Check if the string represents a valid integer
    if (str == NULL || *str == '\0') {
        return 0; // NULL or empty
    }

    // Handle negative numbers
    if (*str == '-') {
        str++;
    }

    // Check if the rest are digits
    while (*str) {
        if (*str < '0' || *str > '9') {
            return 0; // Not a digit
        }
        str++;
    }
    return 1; // Valid integer
}