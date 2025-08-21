//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_HEX_SIZE 512

// Function prototypes
void displayMenu();
void convertToHex(char *input, char *output);
void convertToDec(char *input, char *output);
void convertToBinary(char *input, char *output);
void handleInput(char *input, char *outputHex, char *outputDec, char *outputBin, int choice);

// Enum for menu choices
typedef enum {
    HEX_CONVERSION = 1,
    DEC_CONVERSION,
    BINARY_CONVERSION,
    EXIT
} ConversionChoice;

// Main function
int main() {
    char input[MAX_INPUT_SIZE];
    char outputHex[MAX_HEX_SIZE];
    char outputDec[MAX_HEX_SIZE];
    char outputBin[MAX_HEX_SIZE];
    int choice = 0;

    while (choice != EXIT) {
        displayMenu();
        printf("Enter your choice: ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        choice = atoi(input);

        if (choice >= HEX_CONVERSION && choice <= BINARY_CONVERSION) {
            printf("Enter a number: ");
            fgets(input, MAX_INPUT_SIZE, stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline character

            handleInput(input, outputHex, outputDec, outputBin, choice);
        } else if (choice != EXIT) {
            printf("Invalid choice, please try again.\n");
        }
    }

    printf("Exiting the program.\n");
    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n=== Number Conversion Menu ===\n");
    printf("1. Convert to Hexadecimal\n");
    printf("2. Convert to Decimal\n");
    printf("3. Convert to Binary\n");
    printf("4. Exit\n");
}

// Function to convert number to hexadecimal
void convertToHex(char *input, char *output) {
    int number = atoi(input);
    sprintf(output, "%X", number);
    printf("Hexadecimal: %s\n", output);
}

// Function to convert hexadecimal to decimal
void convertToDec(char *input, char *output) {
    int number = (int)strtol(input, NULL, 16);
    sprintf(output, "%d", number);
    printf("Decimal: %s\n", output);
}

// Function to convert number to binary
void convertToBinary(char *input, char *output) {
    int number = atoi(input);
    int index = 0;
    char binary[33]; // 32 bits + null terminator

    binary[32] = '\0'; // Null-terminate the string
    for (int i = 31; i >= 0; i--) {
        binary[i] = (number % 2) ? '1' : '0';
        number /= 2;
    }

    // Remove leading zeros
    while (binary[index] == '0' && index < 31) {
        index++;
    }

    // Copy to output
    if (index == 32) { // All zeros case
        strcpy(output, "0");
    } else {
        strcpy(output, &binary[index]);
    }
    printf("Binary: %s\n", output);
}

// Function to manage user input based on menu choice
void handleInput(char *input, char *outputHex, char *outputDec, char *outputBin, int choice) {
    switch (choice) {
        case HEX_CONVERSION:
            convertToHex(input, outputHex);
            break;
        case DEC_CONVERSION:
            convertToDec(input, outputDec);
            break;
        case BINARY_CONVERSION:
            convertToBinary(input, outputBin);
            break;
        default:
            printf("Invalid conversion choice.\n");
    }
}