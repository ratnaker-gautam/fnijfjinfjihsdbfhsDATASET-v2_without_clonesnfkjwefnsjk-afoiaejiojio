//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_VALUE 255
#define MIN_COLOR_VALUE 0

// Function to validate RGB values
int isValidRGB(int r, int g, int b) {
    return (r >= MIN_COLOR_VALUE && r <= MAX_COLOR_VALUE) &&
           (g >= MIN_COLOR_VALUE && g <= MAX_COLOR_VALUE) &&
           (b >= MIN_COLOR_VALUE && b <= MAX_COLOR_VALUE);
}

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char* hexCode) {
    sprintf(hexCode, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
int hexToRgb(char* hexCode, int* r, int* g, int* b) {
    if (hexCode[0] != '#' || strlen(hexCode) != 7) return 0;
    sscanf(hexCode + 1, "%02X%02X%02X", r, g, b);
    return 1;
}

// Function to display the menu
void displayMenu() {
    printf("\nColor Code Converter Menu:\n");
    printf("1. RGB to Hexadecimal\n");
    printf("2. Hexadecimal to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

// Function to handle RGB to Hex conversion
void handleRgbToHex() {
    int r, g, b;
    char hexCode[8];

    printf("Enter RGB values (0-255) separated by spaces (R G B): ");
    scanf("%d %d %d", &r, &g, &b);

    if (!isValidRGB(r, g, b)) {
        printf("Invalid RGB values. Make sure values are between 0 and 255.\n");
        return;
    }

    rgbToHex(r, g, b, hexCode);
    printf("Hexadecimal Color Code: %s\n", hexCode);
}

// Function to handle Hex to RGB conversion
void handleHexToRgb() {
    char hexCode[8];
    int r, g, b;

    printf("Enter Hexadecimal color code (e.g., #RRGGBB): ");
    scanf("%s", hexCode);

    if (!hexToRgb(hexCode, &r, &g, &b)) {
        printf("Invalid Hexadecimal format. Please use #RRGGBB format.\n");
        return;
    }

    printf("RGB Color Values: R=%d, G=%d, B=%d\n", r, g, b);
}

// Main function to drive the program
int main() {
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                handleRgbToHex();
                break;
            case 2:
                handleHexToRgb();
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}