//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char* hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
void hexToRgb(const char* hexColor, int* r, int* g, int* b) {
    if (hexColor[0] == '#') {
        sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
    } else {
        sscanf(hexColor, "%02X%02X%02X", r, g, b);
    }
}

// Function to validate if the RGB values are in the proper range
int isValidRgb(int r, int g, int b) {
    return (r >= 0 && r <= 255) && (g >= 0 && g <= 255) && (b >= 0 && b <= 255);
}

// Function to validate the hex color code
int isValidHex(const char* hexColor) {
    if (hexColor[0] != '#' && strlen(hexColor) != 6) {
        return 0;
    }
    for (int i = (hexColor[0] == '#' ? 1 : 0); hexColor[i] != '\0'; i++) {
        if (!((hexColor[i] >= '0' && hexColor[i] <= '9') ||
              (hexColor[i] >= 'A' && hexColor[i] <= 'F') ||
              (hexColor[i] >= 'a' && hexColor[i] <= 'f'))) {
            return 0;
        }
    }
    return 1;
}

// Function to display RGB values
void displayRgb(int r, int g, int b) {
    printf("RGB: (%d, %d, %d)\n", r, g, b);
}

// Function to display Hexadecimal color
void displayHex(const char* hexColor) {
    printf("Hex: %s\n", hexColor);
}

int main() {
    int r, g, b;
    char hexColor[8];
    char option;
    
    while (1) {
        printf("Color Code Converter\n");
        printf("Choose an option:\n");
        printf("1. RGB to Hex\n");
        printf("2. Hex to RGB\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf(" %c", &option);

        switch (option) {
            case '1':
                printf("Enter R (0-255): ");
                scanf("%d", &r);
                printf("Enter G (0-255): ");
                scanf("%d", &g);
                printf("Enter B (0-255): ");
                scanf("%d", &b);
                
                if (isValidRgb(r, g, b)) {
                    rgbToHex(r, g, b, hexColor);
                    displayHex(hexColor);
                } else {
                    printf("Invalid RGB values! Please enter values in the range of 0 to 255.\n");
                }
                break;

            case '2':
                printf("Enter Hex color code (e.g. #FFFFFF or FFFFFF): ");
                char inputHex[8];
                scanf("%s", inputHex);

                if (isValidHex(inputHex)) {
                    hexToRgb(inputHex, &r, &g, &b);
                    displayRgb(r, g, b);
                } else {
                    printf("Invalid Hex color code! Please enter a valid hex code.\n");
                }
                break;

            case '3':
                printf("Exiting the program. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid option! Please select 1, 2, or 3.\n");
        }
        printf("\n");
    }
    
    return 0;
}