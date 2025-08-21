//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants for color conversion
#define RGB_COMPONENTS 3
#define HEX_LENGTH 7

// Function to convert RGB integer to hexadecimal string
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal string to RGB integer
int hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (strlen(hex) != HEX_LENGTH) {
        return -1; // Invalid hexadecimal length
    }

    // Parse the hex values into respective RGB components
    sscanf(hex + 1, "%2X%2X%2X", r, g, b);
    return 0; // Success
}

// Function to get user input and validate the choice
void getUserInput(int *choice) {
    printf("Choose an option:\n");
    printf("1. Convert RGB to Hexadecimal\n");
    printf("2. Convert Hexadecimal to RGB\n");
    printf("3. Exit\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", choice);
    while (*choice < 1 || *choice > 3) {
        printf("Invalid choice. Please enter a number between 1 and 3: ");
        scanf("%d", choice);
    }
}

// Function to convert RGB to hexadecimal
void convertRgbToHex() {
    int r, g, b;
    char hex[HEX_LENGTH];

    printf("Enter RGB values (0-255) separated by spaces:\n");
    printf("R: ");
    scanf("%d", &r);
    printf("G: ");
    scanf("%d", &g);
    printf("B: ");
    scanf("%d", &b);

    if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
        printf("Invalid RGB values. Each value must be between 0 and 255.\n");
        return;
    }

    rgbToHex(r, g, b, hex);
    printf("Hexadecimal representation: %s\n", hex);
}

// Function to convert hexadecimal to RGB
void convertHexToRgb() {
    char hex[HEX_LENGTH];
    int r, g, b;

    printf("Enter a hexadecimal color code (e.g., #FF5733): ");
    scanf("%s", hex);

    if (hexToRgb(hex, &r, &g, &b) == -1) {
        printf("Invalid hexadecimal format. Please provide a valid color code.\n");
        return;
    }

    printf("RGB representation: R=%d, G=%d, B=%d\n", r, g, b);
}

int main() {
    int choice;

    while (1) {
        getUserInput(&choice);

        switch (choice) {
            case 1:
                convertRgbToHex();
                break;

            case 2:
                convertHexToRgb();
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                return 0;

            default:
                // This should never be reached
                fprintf(stderr, "Unexpected error. Please try again.\n");
        }
        
        printf("\n"); // Adding space for better readability
    }

    return 0;
}