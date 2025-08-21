//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
void decimalToHexadecimal(int decimal, char *hexadecimal);
int isValidDecimalInput(char *str);
void printHexadecimal(char *hexadecimal);
void convertAndDisplay(const char *input);

int main() {
    char input[20];
    
    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("=============================================\n");

    while (1) {
        printf("Enter a positive decimal number (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop
        }

        if (isValidDecimalInput(input)) {
            convertAndDisplay(input);
        } else {
            printf("Invalid input. Please enter a valid positive decimal number.\n");
        }
    }

    printf("Thank you for using the Decimal to Hexadecimal Converter!\n");
    return 0;
}

// Convert decimal to hexadecimal
void decimalToHexadecimal(int decimal, char *hexadecimal) {
    int index = 0;

    while (decimal > 0) {
        int remainder = decimal % 16;
        if (remainder < 10) {
            hexadecimal[index++] = remainder + '0'; // Convert to character
        } else {
            hexadecimal[index++] = remainder - 10 + 'A'; // 10-15 to 'A'-'F'
        }
        decimal /= 16; // Integer division
    }

    hexadecimal[index] = '\0'; // Null-terminate the string

    // Reverse the hexadecimal string
    for (int i = 0; i < index / 2; i++) {
        char temp = hexadecimal[i];
        hexadecimal[i] = hexadecimal[index - i - 1];
        hexadecimal[index - i - 1] = temp;
    }
}

// Validate decimal input
int isValidDecimalInput(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0; // Invalid character found
        }
    }
    return 1; // All characters are digits
}

// Print resulting hexadecimal number
void printHexadecimal(char *hexadecimal) {
    printf("Hexadecimal Representation: %s\n", hexadecimal);
}

// Convert input string to decimal and display hexadecimal
void convertAndDisplay(const char *input) {
    int decimal = atoi(input); // Convert string to int

    // Handling edge case if input is zero
    if (decimal == 0) {
        printf("Hexadecimal Representation: 0\n");
        return;
    }

    char hexadecimal[20];
    decimalToHexadecimal(decimal, hexadecimal);
    printHexadecimal(hexadecimal);
}