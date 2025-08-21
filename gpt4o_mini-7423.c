//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB values to HEX
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to print a welcome message
void printWelcomeMessage() {
    printf("**************************\n");
    printf("** C Color Code Converter **\n");
    printf("**************************\n");
    printf("Welcome to the C Color Code Converter!\n");
    printf("Convert RGB values to HEX format easily.\n");
    printf("Let's get started!\n");
    printf("\n");
}

// Function to read RGB values from user
void getRGBValues(int* r, int* g, int* b) {
    printf("Enter the Red value (0-255): ");
    scanf("%d", r);
    printf("Enter the Green value (0-255): ");
    scanf("%d", g);
    printf("Enter the Blue value (0-255): ");
    scanf("%d", b);
}

// Function to validate RGB values
int validateRGB(int r, int g, int b) {
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("!!! ERROR: RGB values must be between 0 and 255 !!!\n");
        return 0;
    }
    return 1;
}

// Function to convert HEX to RGB
void hexToRgb(const char* hex, int* r, int* g, int* b) {
    sscanf(hex, "#%2x%2x%2x", r, g, b);
}

// Function to print the converted values
void printResults(const char* hex, int r, int g, int b) {
    printf("\nConverted Values:\n");
    printf("RGB: (%d, %d, %d)\n", r, g, b);
    printf("HEX: %s\n", hex);
}

// Function to choose conversion direction
void chooseConversion() {
    printf("Choose conversion direction:\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("Enter your choice (1 or 2): ");
}

// Function to handle conversion based on user choice
void handleConversion(int choice) {
    if (choice == 1) {
        int r, g, b;
        char hex[8];
        getRGBValues(&r, &g, &b);
        if (validateRGB(r, g, b)) {
            rgbToHex(r, g, b, hex);
            printResults(hex, r, g, b);
        }
    } else if (choice == 2) {
        char hex[8];
        int r, g, b;
        printf("Enter the HEX value (e.g., #FF5733): ");
        scanf("%s", hex);
        hexToRgb(hex, &r, &g, &b);
        printResults(hex, r, g, b);
    } else {
        printf("!!! Invalid choice. Please run the program again. !!!\n");
    }
}

// Main function to run the Color Code Converter
int main() {
    printWelcomeMessage();

    int choice;
    chooseConversion();
    scanf("%d", &choice);
    handleConversion(choice);

    printf("\nThank you for using the C Color Code Converter!\n");
    printf("Have a colorful day!\n");

    return 0;
}