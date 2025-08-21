//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Function prototypes
void printInstructions();
void convertToHex(char *input);
int isValidDecimal(char *input);
void reverseString(char *str);
void toUpperCase(char *str);

int main() {
    char input[MAX_INPUT_LENGTH];
    
    printInstructions();
    
    while (1) {
        printf("Enter an integer (or 'exit' to quit): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;
        
        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        }

        // Validate input and convert to hexadecimal
        if (isValidDecimal(input)) {
            convertToHex(input);
        } else {
            printf("Invalid input. Please enter a valid integer.\n");
        }
    }
    
    return 0;
}

// Function to print instructions for the user
void printInstructions() {
    printf("===========================================\n");
    printf("          Hexadecimal Converter            \n");
    printf("===========================================\n");
    printf("This program converts decimal integers to hexadecimal.\n");
    printf("To exit the program, type 'exit'.\n");
    printf("===========================================\n");
}

// Function to convert a valid decimal input to hexadecimal
void convertToHex(char *input) {
    int decimal = atoi(input);
    char hex[100];
    int index = 0;

    // Handle zero case separately
    if (decimal == 0) {
        printf("Hexadecimal: 0\n");
        return;
    }

    // Convert to hexadecimal
    while (decimal != 0) {
        int remainder = decimal % 16;
        decimal /= 16;

        // Convert to proper character
        if (remainder < 10) {
            hex[index++] = remainder + '0';
        } else {
            hex[index++] = (remainder - 10) + 'A';
        }
    }
    
    hex[index] = '\0';
    
    // Reverse the string to get correct order
    reverseString(hex);
    
    // Print hexadecimal result
    printf("Hexadecimal: %s\n", hex);
}

// Function to reverse a character string
void reverseString(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to check if the input string is a valid decimal integer
int isValidDecimal(char *input) {
    for (int i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            return 0; // Found a non-digit character
        }
    }
    return 1; // All characters are digits
}