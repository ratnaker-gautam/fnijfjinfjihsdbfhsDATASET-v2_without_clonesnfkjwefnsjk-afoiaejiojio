//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char* hex);
void hexToRgb(const char* hex, int* r, int* g, int* b);
void getInputRGB(int* r, int* g, int* b);
void getInputHex(char* hex);
void displayMenu();
void executeChoice(int choice);

int main() {
    int choice;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Execute user choice
        executeChoice(choice);
    } while (choice != 3);

    return 0;
}

// Display the menu to the user
void displayMenu() {
    printf("\n== Color Code Converter ==\n");
    printf("1. RGB to Hexadecimal\n");
    printf("2. Hexadecimal to RGB\n");
    printf("3. Exit\n");
}

// Execute the action based on user choice
void executeChoice(int choice) {
    if (choice == 1) {
        int r, g, b;
        char hex[8]; // To store hex code

        // Get RGB input from user
        getInputRGB(&r, &g, &b);
        rgbToHex(r, g, b, hex);
        printf("Hexadecimal Color Code: %s\n", hex);
    } else if (choice == 2) {
        char hex[7]; // Hex color code input
        int r, g, b;

        // Get Hex input from user
        getInputHex(hex);
        hexToRgb(hex, &r, &g, &b);
        printf("RGB Color Code: (%d, %d, %d)\n", r, g, b);
    } else if (choice == 3) {
        printf("Exiting the Color Converter. Thank you!\n");
    } else {
        printf("Invalid choice! Please try again.\n");
    }
}

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char* hex) {
    snprintf(hex, 8, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
void hexToRgb(const char* hex, int* r, int* g, int* b) {
    // Extract RGB components from the hex string
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to get RGB input from the user
void getInputRGB(int* r, int* g, int* b) {
    printf("Enter Red component (0-255): ");
    scanf("%d", r);
    printf("Enter Green component (0-255): ");
    scanf("%d", g);
    printf("Enter Blue component (0-255): ");
    scanf("%d", b);

    // Validating RGB values
    if (*r < 0 || *r > 255 || *g < 0 || *g > 255 || *b < 0 || *b > 255) {
        printf("Invalid RGB values. They must be between 0 and 255.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to get Hex input from the user
void getInputHex(char* hex) {
    printf("Enter Hexadecimal color code (e.g. #AARRGGBB): ");
    scanf("%s", hex);
    
    // Validating Hex string format
    if (strlen(hex) != 7 || hex[0] != '#') {
        printf("Error! Hexadecimal format must start with '#' and be followed by 6 hex digits.\n");
        exit(EXIT_FAILURE);
    }
}