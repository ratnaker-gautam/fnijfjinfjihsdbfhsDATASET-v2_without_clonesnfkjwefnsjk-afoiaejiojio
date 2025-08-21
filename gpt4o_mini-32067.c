//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 20
#define MAX_HEX_LENGTH (MAX_INPUT_LENGTH * 2)

void displayBanner() {
    printf("===========================================\n");
    printf("         Hexadecimal Converter             \n");
    printf("===========================================\n");
}

void displayInstructions() {
    printf("Instructions:\n");
    printf("1. Enter an integer (base 10) to convert it to hexadecimal.\n");
    printf("2. Type 'exit' to quit the program.\n");
}

void convertToHex(int number, char* hexBuffer) {
    sprintf(hexBuffer, "%X", number);
}

void handleInput(char* inputBuffer) {
    if (strcmp(inputBuffer, "exit") == 0) {
        printf("Exiting the program. Goodbye!\n");
        exit(0);
    }

    char* endPtr;
    long number = strtol(inputBuffer, &endPtr, 10);

    if (*endPtr != '\0') {
        printf("Invalid input! Please enter a valid integer or 'exit'.\n");
    } else {
        char hexBuffer[MAX_HEX_LENGTH];
        convertToHex((int)number, hexBuffer);
        printf("Decimal: %d => Hexadecimal: %s\n", (int)number, hexBuffer);
    }
}

int main() {
    char inputBuffer[MAX_INPUT_LENGTH];

    displayBanner();
    displayInstructions();

    while (1) {
        printf("Enter a number (or 'exit' to quit): ");
        if (fgets(inputBuffer, MAX_INPUT_LENGTH, stdin)) {
            inputBuffer[strcspn(inputBuffer, "\n")] = '\0'; // Remove newline character
            handleInput(inputBuffer);
        } else {
            printf("Error reading input. Please try again.\n");
            // Clear the input buffer
            while (getchar() != '\n');
        }
    }

    return 0;
}