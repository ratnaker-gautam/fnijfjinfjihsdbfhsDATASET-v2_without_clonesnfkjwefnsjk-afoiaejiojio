//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256

// Function Prototypes
void printInstructions();
void convertToHex(char *input);
void printHexValue(int decimalValue);
void clearBuffer();

int main() {
    char inputString[MAX_INPUT];
    
    printInstructions();
    
    while (1) {
        printf("Enter a decimal number (or type 'exit' to quit): ");
        fgets(inputString, MAX_INPUT, stdin);
        clearBuffer();

        // Remove newline character from the input
        inputString[strcspn(inputString, "\n")] = 0;  

        // Check for exit condition
        if (strcmp(inputString, "exit") == 0) {
            printf("Thanks for using the Hexadecimal Converter! Goodbye!\n");
            break;
        }

        // Convert input to an integer
        int decimalValue = atoi(inputString);
        if (decimalValue == 0 && strcmp(inputString, "0") != 0) {
            printf("Invalid input! Please enter a valid decimal number.\n");
            continue;
        }

        // Convert to hexadecimal and display result
        convertToHex(inputString);
    }
    
    return 0;
}

// Function to print instructions for the user
void printInstructions() {
    printf("*************************************\n");
    printf("* Welcome to the Hexadecimal Converter! *\n");
    printf("*************************************\n");
    printf("* Enter a decimal number, and I will  *\n");
    printf("* display its hexadecimal equivalent.  *\n");
    printf("* Type 'exit' to quit the application. *\n");
    printf("*************************************\n");
}

// Function to convert a decimal number to hexadecimal
void convertToHex(char *input) {
    int decimalValue = atoi(input);
    printf("Decimal: %d -> Hexadecimal: ", decimalValue);
    printHexValue(decimalValue);
}

// Function to print the hexadecimal equivalent of a decimal number
void printHexValue(int decimalValue) {
    if (decimalValue == 0) {
        printf("0\n");
        return;
    }

    char hexValue[10];
    int index = 0;

    // Division method to convert decimal to hexadecimal
    while (decimalValue > 0) {
        int remainder = decimalValue % 16;
        if (remainder < 10) {
            hexValue[index++] = remainder + '0';
        } else {
            hexValue[index++] = (remainder - 10) + 'A';
        }
        decimalValue /= 16;
    }

    // Print the hexadecimal value in reverse order
    printf("0x");
    for (int i = index - 1; i >= 0; i--) {
        putchar(hexValue[i]);
    }
    printf("\n");
}

// Function to clear the input buffer if there are extra characters
void clearBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}