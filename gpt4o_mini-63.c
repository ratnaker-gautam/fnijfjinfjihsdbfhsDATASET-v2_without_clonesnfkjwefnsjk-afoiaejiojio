//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_LENGTH 255

typedef enum {
    RGB_TO_HEX,
    HEX_TO_RGB,
    INVALID_OPTION
} ConversionOption;

void rgbToHex(int r, int g, int b, char *hexResult) {
    sprintf(hexResult, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    if (sscanf(hexColor, "#%2x%2x%2x", r, g, b) != 3) {
        printf("Invalid HEX color format.\n");
    }
}

void displayMenu() {
    printf("Color Code Converter\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");
    printf("Please select an option (1-3): ");
}

ConversionOption getUserChoice() {
    int choice;
    scanf("%d", &choice);
    switch (choice) {
        case 1: return RGB_TO_HEX;
        case 2: return HEX_TO_RGB;
        case 3: return INVALID_OPTION;
        default:
            printf("Invalid choice. Please try again.\n");
            return INVALID_OPTION;
    }
}

void convertRgbToHex() {
    int r, g, b;
    char hexColor[8];

    printf("Enter RGB values (0-255) separated by spaces: ");
    scanf("%d %d %d", &r, &g, &b);
    
    if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
        printf("Invalid RGB values. Please enter values between 0 and 255.\n");
        return;
    }

    rgbToHex(r, g, b, hexColor);
    printf("HEX Color: %s\n", hexColor);
}

void convertHexToRgb() {
    char hexColor[MAX_LENGTH];
    int r, g, b;

    printf("Enter HEX color (e.g., #FF5733): ");
    scanf("%s", hexColor);
    
    hexToRgb(hexColor, &r, &g, &b);
    if (r >= 0 && g >= 0 && b >= 0) {
        printf("RGB Color: (%d, %d, %d)\n", r, g, b);
    }
}

int main() {
    ConversionOption option;

    while (1) {
        displayMenu();
        option = getUserChoice();

        if (option == INVALID_OPTION) {
            continue;
        }

        if (option == RGB_TO_HEX) {
            convertRgbToHex();
        } else if (option == HEX_TO_RGB) {
            convertHexToRgb();
        } else {
            break; // Exit the program
        }

        printf("\n");
    }

    printf("Thank you for using the Color Code Converter!\n");
    return 0;
}