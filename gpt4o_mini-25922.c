//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
int hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex, "#%02X%02X%02X", r, g, b) != 3) {
        return 0; // Failed to parse
    }
    return 1; // Successfully parsed
}

// Function to display the menu
void displayMenu() {
    printf("Color Code Converter\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

// Main function
int main() {
    int choice;
    char hex[8];
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter RGB values (r g b): ");
                scanf("%d %d %d", &r, &g, &b);
                
                // Validate RGB range
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Error: RGB values must be in the range 0-255.\n");
                    break;
                }
                
                rgbToHex(r, g, b, hex);
                printf("Hexadecimal value: %s\n", hex);
                break;

            case 2:
                printf("Enter Hexadecimal value (e.g., #FF5733): ");
                scanf("%s", hex);
                
                // Validate format
                if (hex[0] != '#' || strlen(hex) != 7) {
                    printf("Error: Please enter a valid hexadecimal value.\n");
                    break;
                }

                if (!hexToRgb(hex, &r, &g, &b)) {
                    printf("Error: Failed to convert hex to RGB. Please check the format.\n");
                } else {
                    printf("RGB values: %d %d %d\n", r, g, b);
                }
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);

            default:
                printf("Error: Invalid choice. Please select a valid option.\n");
        }
        printf("\n");
    }
    return 0;
}