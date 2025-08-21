//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char *hex) {
    snprintf(hex, 8, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

// Function to display the color in RGB format
void displayRgb(int r, int g, int b) {
    printf("RGB(%d, %d, %d)\n", r, g, b);
}

// Function to display the color in Hex format
void displayHex(const char *hex) {
    printf("Hex: %s\n", hex);
}

// Function to prompt for user input and validate RGB values
void getRgbInput(int *r, int *g, int *b) {
    while (1) {
        printf("Enter RGB values (0-255) separated by spaces: ");
        if (scanf("%d %d %d", r, g, b) != 3) {
            printf("Invalid input. Please try again.\n");
            while(getchar() != '\n'); // clear the buffer
            continue;
        }
        if ((*r >= 0 && *r <= 255) && (*g >= 0 && *g <= 255) && (*b >= 0 && *b <= 255)) {
            break;
        } else {
            printf("RGB values must be between 0 and 255. Please try again.\n");
        }
    }
}

// Function to prompt for user input and validate Hex value
void getHexInput(char *hex) {
    while (1) {
        printf("Enter Hex value (e.g. #FF5733): ");
        scanf("%s", hex);
        if (strlen(hex) == 7 && hex[0] == '#') {
            int r, g, b;
            hexToRgb(hex, &r, &g, &b);
            if (r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255) {
                break;
            }
        }
        printf("Invalid hex input. Please try again.\n");
    }
}

// Main function to drive the converter program
int main() {
    int option;
    char hex[8];
    int r, g, b;

    printf("Welcome to the Color Code Converter!\n");
    printf("Choose an option:\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");

    while (1) {
        printf("Enter your choice: ");
        if (scanf("%d", &option) != 1) {
            printf("Invalid choice. Please try again.\n");
            while(getchar() != '\n'); // clear buffer
            continue;
        }

        switch (option) {
            case 1:
                getRgbInput(&r, &g, &b);
                rgbToHex(r, g, b, hex);
                displayHex(hex);
                break;
            case 2:
                getHexInput(hex);
                hexToRgb(hex, &r, &g, &b);
                displayRgb(r, g, b);
                break;
            case 3:
                printf("Exiting program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid option. Please select 1, 2, or 3.\n");
        }
    }

    return 0;
}