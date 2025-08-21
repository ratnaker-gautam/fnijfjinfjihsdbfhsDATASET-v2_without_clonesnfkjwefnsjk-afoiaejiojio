//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex, "#%02X%02X%02X", r, g, b) != 3) {
        fprintf(stderr, "Invalid hex format\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the menu
void displayMenu() {
    printf("\n");
    printf("=== Color Code Converter ===\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Exit\n");
    printf("============================\n");
    printf("Please select an option: ");
}

// Function to clear input buffer
void clearInputBuffer() {
    while (getchar() != '\n');
}

// Function to handle RGB to Hex conversion
void handleRgbToHex() {
    int r, g, b;
    char hex[8];

    printf("Enter the Red component (0-255): ");
    scanf("%d", &r);
    clearInputBuffer();

    printf("Enter the Green component (0-255): ");
    scanf("%d", &g);
    clearInputBuffer();

    printf("Enter the Blue component (0-255): ");
    scanf("%d", &b);
    clearInputBuffer();

    if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
        fprintf(stderr, "Invalid RGB values. Must be between 0 and 255.\n");
        return;
    }

    rgbToHex(r, g, b, hex);
    printf("The hex color code is: %s\n", hex);
}

// Function to handle Hex to RGB conversion
void handleHexToRgb() {
    char hex[8];
    int r, g, b;

    printf("Enter the Hex color code (e.g., #FF5733): ");
    fgets(hex, sizeof(hex), stdin);
    hex[strcspn(hex, "\n")] = 0; // Remove trailing newline character

    hexToRgb(hex, &r, &g, &b);
    printf("The RGB color components are: R(%d), G(%d), B(%d)\n", r, g, b);
}

// Main function
int main() {
    int option;

    while (1) {
        displayMenu();
        scanf("%d", &option);
        clearInputBuffer();

        switch (option) {
            case 1:
                handleRgbToHex();
                break;
                
            case 2:
                handleHexToRgb();
                break;

            case 3:
                printf("Exiting the program. Thank you for using the Color Code Converter!\n");
                return 0;

            default:
                fprintf(stderr, "Invalid option. Please select a valid option.\n");
                break;
        }
    }

    return 0;
}