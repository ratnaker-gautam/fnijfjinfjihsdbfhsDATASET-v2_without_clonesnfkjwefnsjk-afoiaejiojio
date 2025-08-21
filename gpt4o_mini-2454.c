//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char *hexColor);
void hexToRgb(const char *hexColor, int *r, int *g, int *b);
int validHexColor(const char *hexColor);

// Main function
int main() {
    int choice;
    char hexColor[7]; // Buffer for Hex color code
    int r, g, b;

    printf("🎨 Welcome to the Color Code Converter! 🌈\n");
    
    // Menu loop
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Convert RGB to Hex\n");
        printf("2. Convert Hex to RGB\n");
        printf("3. Exit\n");
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("🎨 RGB to Hex Conversion! 🎨\n");
                printf("Enter the RED value (0-255): ");
                scanf("%d", &r);
                printf("Enter the GREEN value (0-255): ");
                scanf("%d", &g);
                printf("Enter the BLUE value (0-255): ");
                scanf("%d", &b);

                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("🚫 Invalid RGB values! Please enter values in the range of 0-255.\n");
                    continue;
                }

                char hexColorResult[7];
                rgbToHex(r, g, b, hexColorResult);
                printf("🌈 The Hex color code is: #%s\n", hexColorResult);
                break;

            case 2:
                printf("🎨 Hex to RGB Conversion! 🎨\n");
                printf("Enter a Hex color code (without #): ");
                scanf("%s", hexColor);

                // Validate Hex color
                if (!validHexColor(hexColor)) {
                    printf("🚫 Invalid Hex color code! Must be 6 characters long and contain only 0-9 and A-F.\n");
                    continue;
                }

                hexToRgb(hexColor, &r, &g, &b);
                printf("🌈 The RGB value is: (%d, %d, %d)\n", r, g, b);
                break;

            case 3:
                printf("🎉 Thank you for using the Color Code Converter! Goodbye! 🎉\n");
                exit(0);

            default:
                printf("🚫 Invalid choice! Please select a valid option.\n");
                break;
        }
    }

    return 0;
}

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    sscanf(hexColor, "%2X%2X%2X", r, g, b);
}

// Function to validate a Hex color code
int validHexColor(const char *hexColor) {
    return (strlen(hexColor) == 6) && 
           (strspn(hexColor, "0123456789ABCDEFabcdef") == 6);
}