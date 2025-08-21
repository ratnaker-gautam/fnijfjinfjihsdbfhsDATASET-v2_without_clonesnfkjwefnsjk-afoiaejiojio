//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
void rgbToHex(int r, int g, int b, char *hexCode);
void hexToRgb(const char *hexCode, int *r, int *g, int *b);
void printMenu();
void handleRgbInput();
void handleHexInput();

// Main function
int main() {
    int choice;

    while (1) {
        printMenu();
        printf("Enter your choice (1 or 2, or 0 to exit): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                handleRgbInput();
                break;
            case 2:
                handleHexInput();
                break;
            case 0:
                printf("Exiting... Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    }
    return 0;
}

// Function to print the options menu
void printMenu() {
    printf("Color Code Converter\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("0. Exit\n");
}

// Function to convert RGB to HEX
void rgbToHex(int r, int g, int b, char *hexCode) {
    sprintf(hexCode, "#%02X%02X%02X", r, g, b);
}

// Function to convert HEX to RGB
void hexToRgb(const char *hexCode, int *r, int *g, int *b) {
    if (sscanf(hexCode + 1, "%02X%02X%02X", r, g, b) != 3) {
        printf("Invalid HEX code format!\n");
        exit(EXIT_FAILURE);
    }
}

// Function to handle RGB input
void handleRgbInput() {
    int r, g, b;
    char hexCode[8]; // 7 chars + null terminator

    printf("Enter RGB values (0-255) separated by spaces (e.g., 255 0 0): ");
    if (scanf("%d %d %d", &r, &g, &b) != 3 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Invalid RGB values. Please enter values from 0 to 255.\n");
        return;
    }

    rgbToHex(r, g, b, hexCode);
    printf("HEX Code: %s\n", hexCode);
}

// Function to handle HEX input
void handleHexInput() {
    char hexCode[8];
    int r, g, b;

    printf("Enter HEX code (e.g., #FF0000): ");
    scanf("%s", hexCode);

    if (strlen(hexCode) != 7 || hexCode[0] != '#') {
        printf("Invalid HEX code. Please enter in the format #RRGGBB.\n");
        return;
    }

    hexToRgb(hexCode, &r, &g, &b);
    printf("RGB Values: (%d, %d, %d)\n", r, g, b);
}