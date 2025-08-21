//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

void displayMenu() {
    printf("Welcome to the Color Code Converter!\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("Please choose an option (1, 2, or 3): ");
}

int main() {
    int choice;
    char hexColor[8];
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter RGB values (0-255) separated by spaces (e.g., 255 0 0 for Red): ");
                scanf("%d %d %d", &r, &g, &b);

                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Error: Please enter valid RGB values (0-255).\n\n");
                } else {
                    rgbToHex(r, g, b, hexColor);
                    printf("Hex color code: %s\n\n", hexColor);
                }
                break;

            case 2:
                printf("Enter Hex color code (e.g., #FF0000 for Red): ");
                scanf("%s", hexColor);

                if (hexColor[0] != '#' || strlen(hexColor) != 7) {
                    printf("Error: Please enter a valid Hex color code.\n\n");
                } else {
                    hexToRgb(hexColor, &r, &g, &b);
                    printf("RGB values: %d %d %d\n\n", r, g, b);
                }
                break;
                
            case 3:
                printf("Thank you for using the Color Code Converter! Goodbye!\n");
                exit(0);

            default:
                printf("Error: Please enter a valid choice (1, 2, or 3).\n\n");
                break;
        }
    }

    return 0;
}