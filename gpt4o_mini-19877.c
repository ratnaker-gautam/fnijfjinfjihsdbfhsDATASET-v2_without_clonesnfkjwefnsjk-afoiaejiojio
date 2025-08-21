//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_INPUT_SIZE 256
#define OUTPUT_SIZE 64

void clearScreen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void displayWelcomeMessage() {
    printf("=========================================\n");
    printf("   Welcome to the Cyberpunk Hex Converter\n");
    printf("=========================================\n");
    printf("     Enter a decimal number to convert\n");
    printf("       to its hexadecimal representation.\n");
    printf("=========================================\n");
}

char *decimalToHex(int decimal) {
    static char hexString[OUTPUT_SIZE];
    snprintf(hexString, sizeof(hexString), "0x%X", decimal);
    return hexString;
}

void getInput(char *inputBuffer) {
    printf("> ");
    fgets(inputBuffer, MAX_INPUT_SIZE, stdin);
    size_t length = strlen(inputBuffer);
    if (length > 0 && inputBuffer[length - 1] == '\n') {
        inputBuffer[length - 1] = '\0';  // Remove newline character
    }
}

int validateInput(char *input) {
    for (int i = 0; input[i]; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid input
        }
    }
    return 1; // Valid input
}

void handleConversion(char *input) {
    int decimalValue = atoi(input);
    char *hexValue = decimalToHex(decimalValue);
    printf("Decimal: %d => Hexadecimal: %s\n", decimalValue, hexValue);
}

void waitForUser() {
    printf("\nPress Enter to continue...\n");
    getchar();
}

int main() {
    char inputBuffer[MAX_INPUT_SIZE];
    int running = 1;

    while (running) {
        clearScreen();
        displayWelcomeMessage();

        getInput(inputBuffer);

        if (strcmp(inputBuffer, "exit") == 0) {
            printf("Exiting the cybernetic realm. Stay sharp!\n");
            running = 0;
            continue;
        }

        if (!validateInput(inputBuffer)) {
            printf("Error: Invalid input. Enter a valid decimal number.\n");
            waitForUser();
            continue;
        }

        handleConversion(inputBuffer);
        waitForUser();
    }

    return 0;
}