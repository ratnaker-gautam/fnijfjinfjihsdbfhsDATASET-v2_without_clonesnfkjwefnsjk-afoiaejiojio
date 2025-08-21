//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 20

// Function prototypes
void toHexadecimal(int decimal, char *hexadecimal);
int validateInput(char *input);
void clearBuffer();

// Main function
int main() {
    char input[MAX_LENGTH];
    int decimal;
    char hexadecimal[MAX_LENGTH];

    while (1) {
        printf("Enter a decimal number to convert to hexadecimal (or 'exit' to quit): ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from input
        clearBuffer();

        if (strcmp(input, "exit\n") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Validate input
        if (validateInput(input)) {
            decimal = atoi(input);
            toHexadecimal(decimal, hexadecimal);
            printf("Decimal: %d -> Hexadecimal: %s\n", decimal, hexadecimal);
        } else {
            printf("Invalid input. Please enter a valid decimal number.\n");
        }
    }

    return 0;
}

// Function to convert decimal to hexadecimal
void toHexadecimal(int decimal, char *hexadecimal) {
    int index = 0;

    // Handle zero explicitly
    if (decimal == 0) {
        strcpy(hexadecimal, "0");
        return;
    }

    while (decimal > 0) {
        int remainder = decimal % 16;
        
        // Convert remainder to hexadecimal character
        if (remainder < 10) {
            hexadecimal[index++] = remainder + '0';
        } else {
            hexadecimal[index++] = remainder - 10 + 'A';
        }
        
        decimal /= 16;
    }

    // Reverse the string to get the final hexadecimal number
    hexadecimal[index] = '\0';
    strrev(hexadecimal);
}

// Function to reverse a string
void strrev(char *str) {
    int i, j;
    char temp;
    int length = strlen(str);
    for (i = 0, j = length - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to validate input
int validateInput(char *input) {
    for (int i = 0; i < strlen(input) - 1; i++) { // Ignore newline character
        if (!isdigit(input[i])) {
            return 0; // Invalid input if non-digit character is found
        }
    }
    return 1; // Input is valid
}

// Function to clear the input buffer of newline character
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}