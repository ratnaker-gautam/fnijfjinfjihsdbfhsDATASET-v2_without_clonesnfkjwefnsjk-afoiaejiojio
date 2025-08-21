//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char* hex, int* r, int* g, int* b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

// Function to display menu options to the user
void displayMenu() {
    printf("Color Code Converter\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("Select an option (1-3): ");
}

// Main function to drive the color converter program
int main() {
    int choice;
    char hexColor[8];
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: // RGB to Hex Conversion
                printf("Enter R (0-255): ");
                scanf("%d", &r);
                printf("Enter G (0-255): ");
                scanf("%d", &g);
                printf("Enter B (0-255): ");
                scanf("%d", &b);
                
                // Validate RGB values
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Invalid RGB values. Please enter values in the range of 0-255.\n");
                } else {
                    rgbToHex(r, g, b, hexColor);
                    printf("Hex Color Code: %s\n", hexColor);
                }
                break;

            case 2: // Hex to RGB Conversion
                printf("Enter Hex Color Code (#RRGGBB): ");
                scanf("%s", hexColor);
                
                // Validate the format of the hex color code
                if (hexColor[0] != '#' || strlen(hexColor) != 7) {
                    printf("Invalid Hex color code. Please enter in the format #RRGGBB.\n");
                } else {
                    hexToRgb(hexColor, &r, &g, &b);
                    printf("RGB Color Code: R=%d, G=%d, B=%d\n", r, g, b);
                }
                break;

            case 3: // Exit the program
                printf("Exiting the Color Code Converter. Goodbye!\n");
                exit(0);
                break;

            default:
                printf("Invalid choice. Please select a valid option.\n");
                break;
        }
        printf("\n");
    }

    return 0;
}