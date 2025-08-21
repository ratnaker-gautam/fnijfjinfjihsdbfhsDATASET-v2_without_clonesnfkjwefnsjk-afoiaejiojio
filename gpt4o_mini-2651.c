//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
}

// Function to display the menu
void displayMenu() {
    printf("Color Code Converter\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("Select an option: ");
}

// Function to validate integer input
int getValidInt(char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= 0 && value <= 255) {
            return value;
        } else {
            printf("Invalid input. Please enter a number between 0 and 255.\n");
            while (getchar() != '\n'); // clear the buffer
        }
    }
}

// Function to validate hex color input
void getValidHex(char *hexColor) {
    while (1) {
        printf("Enter a hex color code (format: #RRGGBB): ");
        scanf("%s", hexColor);
        if (hexColor[0] == '#' && strlen(hexColor) == 7) {
            int r, g, b;
            sscanf(hexColor + 1, "%02X%02X%02X", &r, &g, &b);
            if (r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255) {
                break;
            }
        }
        printf("Invalid hex color code. Please try again.\n");
    }
}

int main() {
    int choice;
    char hexColor[8];
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: // RGB to Hex
                r = getValidInt("Enter Red (0-255): ");
                g = getValidInt("Enter Green (0-255): ");
                b = getValidInt("Enter Blue (0-255): ");
                rgbToHex(r, g, b, hexColor);
                printf("Hex Color Code: %s\n", hexColor);
                break;
            case 2: // Hex to RGB
                getValidHex(hexColor);
                hexToRgb(hexColor, &r, &g, &b);
                printf("RGB Values: (%d, %d, %d)\n", r, g, b);
                break;
            case 3: // Exit
                printf("Exiting the program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }

    return 0;
}