//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    if (hexColor[0] == '#') {
        sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
    } else {
        sscanf(hexColor, "%02X%02X%02X", r, g, b);
    }
}

// Function to validate RGB input
int validateRgb(int r, int g, int b) {
    return (r >= 0 && r <= 255) && (g >= 0 && g <= 255) && (b >= 0 && b <= 255);
}

// Function to validate Hex input
int validateHex(const char *hexColor) {
    return (strlen(hexColor) == 7 && hexColor[0] == '#') || 
           (strlen(hexColor) == 6);
}

// Function to get the user's choice
int getUserChoice() {
    int choice;
    printf("Choose an option:\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

// Function to handle RGB to Hex conversion
void handleRgbToHex() {
    int r, g, b;
    char hexColor[8];  // 7 characters for hex + 1 null terminator

    printf("Enter RGB values separated by spaces (R G B): ");
    scanf("%d %d %d", &r, &g, &b);

    if (validateRgb(r, g, b)) {
        rgbToHex(r, g, b, hexColor);
        printf("RGB(%d, %d, %d) -> Hex: %s\n", r, g, b, hexColor);
    } else {
        printf("Error: RGB values must be between 0 and 255.\n");
    }
}

// Function to handle Hex to RGB conversion
void handleHexToRgb() {
    char hexColor[8];
    int r, g, b;

    printf("Enter Hex color (format: #RRGGBB or RRGGBB): ");
    scanf("%s", hexColor);

    if (validateHex(hexColor)) {
        hexToRgb(hexColor, &r, &g, &b);
        printf("Hex: %s -> RGB(%d, %d, %d)\n", hexColor, r, g, b);
    } else {
        printf("Error: Invalid Hex format. Must be #RRGGBB or RRGGBB.\n");
    }
}

// Main function
int main() {
    int choice;

    do {
        choice = getUserChoice();

        switch (choice) {
            case 1:
                handleRgbToHex();
                break;
            case 2:
                handleHexToRgb();
                break;
            case 3:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please select again.\n");
        }
        printf("\n");
    } while (choice != 3);

    return 0;
}