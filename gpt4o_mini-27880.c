//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// A function to convert RGB color to hexadecimal format
void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

// A function to convert hexadecimal color string to RGB format
void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    if(hexColor[0] == '#') {
        sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
    } else {
        printf("Invalid hex color format.\n");
    }
}

// Function to display a menu and get user choice
int displayMenu() {
    int choice;
    printf("\nColor Code Converter\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

// Function to handle RGB to Hex conversion
void handleRgbToHex() {
    int r, g, b;
    char hexColor[8];

    printf("Enter RGB values (0-255) separated by spaces: ");
    scanf("%d %d %d", &r, &g, &b);

    if(r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Error: RGB values must be in the range 0-255.\n");
        return;
    }

    rgbToHex(r, g, b, hexColor);
    printf("Hex Color: %s\n", hexColor);
}

// Function to handle Hex to RGB conversion
void handleHexToRgb() {
    char hexColor[8];
    int r, g, b;

    printf("Enter Hex color (e.g., #FFFFFF or FFFFFF): ");
    scanf("%s", hexColor);

    hexToRgb(hexColor, &r, &g, &b);
    printf("RGB Color: (%d, %d, %d)\n", r, g, b);
}

int main() {
    int choice;

    while(1) {
        choice = displayMenu();

        switch(choice) {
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
                break;
        }
    }

    return 0;
}