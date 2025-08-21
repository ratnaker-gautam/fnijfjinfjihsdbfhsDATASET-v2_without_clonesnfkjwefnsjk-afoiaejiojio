//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char hex[]) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(char hex[], int *r, int *g, int *b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to get user input for RGB
void getRgbInput(int *r, int *g, int *b) {
    printf("Enter the RGB values:\n");
    printf("Red (0-255): ");
    scanf("%d", r);
    printf("Green (0-255): ");
    scanf("%d", g);
    printf("Blue (0-255): ");
    scanf("%d", b);
}

// Function to get user input for Hex
void getHexInput(char hex[]) {
    printf("Enter the Hex color code (Format: #RRGGBB): ");
    scanf("%s", hex);
}

// Main function
int main() {
    int choice;
    char hex[8];
    int r, g, b;

    while (1) {
        printf("\nColor Code Converter\n");
        printf("1. RGB to Hex\n");
        printf("2. Hex to RGB\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        
        // Handle user's choice
        switch (choice) {
            case 1:
                getRgbInput(&r, &g, &b);
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("RGB values should be between 0 and 255.\n");
                } else {
                    rgbToHex(r, g, b, hex);
                    printf("Hex Color Code: %s\n", hex);
                }
                break;

            case 2:
                getHexInput(hex);
                hexToRgb(hex, &r, &g, &b);
                printf("RGB Values: R: %d, G: %d, B: %d\n", r, g, b);
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}