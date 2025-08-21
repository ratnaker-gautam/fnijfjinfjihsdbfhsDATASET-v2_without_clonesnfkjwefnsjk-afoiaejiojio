//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB color to HEX
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert HEX color to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++;
    }
    sscanf(hex, "%02X%02X%02X", r, g, b);
}

// Function to display menu
void displayMenu() {
    printf("Color Code Converter\n");
    printf("====================\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");
    printf("====================\n");
    printf("Select an option: ");
}

// Function to handle RGB to HEX conversion
void handleRgbToHex() {
    int r, g, b;
    char hex[8];

    printf("Enter R (0-255): ");
    scanf("%d", &r);
    printf("Enter G (0-255): ");
    scanf("%d", &g);
    printf("Enter B (0-255): ");
    scanf("%d", &b);

    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Invalid RGB value! Please enter values between 0 and 255.\n");
        return;
    }

    rgbToHex(r, g, b, hex);
    printf("Hexadecimal Color: %s\n", hex);
}

// Function to handle HEX to RGB conversion
void handleHexToRgb() {
    char hex[8];
    int r, g, b;

    printf("Enter HEX color code (e.g., #FF5733 or FF5733): ");
    scanf("%s", hex);

    if (strlen(hex) != 7 && strlen(hex) != 6) {
        printf("Invalid HEX code! Please enter a valid HEX code.\n");
        return;
    }

    hexToRgb(hex, &r, &g, &b);
    printf("RGB Color: (%d, %d, %d)\n", r, g, b);
}

int main() {
    int option = 0;

    while (option != 3) {
        displayMenu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                handleRgbToHex();
                break;
            case 2:
                handleHexToRgb();
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please choose a valid option.\n");
                break;
        }
        printf("\n");
    }

    return 0;
}