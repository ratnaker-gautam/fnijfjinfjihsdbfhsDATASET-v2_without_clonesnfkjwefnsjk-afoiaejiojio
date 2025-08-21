//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB values to Hexadecimal representation
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal string to RGB values
int hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex, "#%02x%02x%02x", r, g, b) != 3) {
        return -1; // Invalid hex format
    }
    return 0; // Success
}

// Function to display menu options
void displayMenu() {
    printf("\nColor Code Converter\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("Select an option: ");
}

// Main function to drive the program
int main() {
    int choice;
    char hex[8];
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter RGB values (0-255, space-separated): ");
                scanf("%d %d %d", &r, &g, &b);
                if (r < 0 || g < 0 || b < 0 || r > 255 || g > 255 || b > 255) {
                    printf("Error: Please enter valid RGB values between 0 and 255.\n");
                } else {
                    rgbToHex(r, g, b, hex);
                    printf("Hexadecimal representation: %s\n", hex);
                }
                break;
            case 2:
                printf("Enter Hexadecimal value (e.g., #FF5733): ");
                scanf("%s", hex);
                if (hexToRgb(hex, &r, &g, &b) == 0) {
                    printf("RGB representation: (%d, %d, %d)\n", r, g, b);
                } else {
                    printf("Error: Invalid hexadecimal format.\n");
                }
                break;
            case 3:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Error: Please select a valid option (1-3).\n");
        }
    }
    return 0;
}