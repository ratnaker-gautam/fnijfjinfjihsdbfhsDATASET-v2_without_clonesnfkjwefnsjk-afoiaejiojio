//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB to Hexadecimal color code
void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB color code
void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    if (sscanf(hexColor, "#%02X%02X%02X", r, g, b) != 3) {
        fprintf(stderr, "Invalid Hex color code.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the menu options
void displayMenu() {
    printf("=== Color Code Converter ===\n");
    printf("1. RGB to Hexadecimal\n");
    printf("2. Hexadecimal to RGB\n");
    printf("3. Exit\n");
    printf("===========================\n");
}

// Function to handle user selection
void handleUserSelection(int choice) {
    if (choice == 1) {
        int r, g, b;
        char hexColor[8]; // For storing hexadecimal color code, it can store up to 7 chars + null terminator

        printf("Enter RGB values (0-255) separated by spaces (e.g., 255 0 0): ");
        scanf("%d %d %d", &r, &g, &b);

        // Validate the RGB values
        if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
            fprintf(stderr, "RGB values must be between 0 and 255.\n");
            return;
        }

        rgbToHex(r, g, b, hexColor);
        printf("Hexadecimal Color Code: %s\n", hexColor);
    } else if (choice == 2) {
        char hexColor[8];
        int r, g, b;

        printf("Enter Hexadecimal color code (e.g., #FF0000): ");
        scanf("%7s", hexColor); // Read up to 7 characters to avoid buffer overflow

        hexToRgb(hexColor, &r, &g, &b);
        printf("RGB Color Code: (%d, %d, %d)\n", r, g, b);
    } else if (choice == 3) {
        printf("Exiting the program. Thank you!\n");
        exit(EXIT_SUCCESS);
    } else {
        fprintf(stderr, "Invalid selection. Please try again.\n");
    }
}

// Main function to drive the program
int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Please select an option: ");
        scanf("%d", &choice);
        handleUserSelection(choice);
    }

    return 0;
}