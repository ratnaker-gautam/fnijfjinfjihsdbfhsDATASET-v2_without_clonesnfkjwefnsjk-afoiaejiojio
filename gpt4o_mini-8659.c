//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void hexToRgb(const char* hex, int* r, int* g, int* b) {
    sscanf(hex, "#%02x%02x%02x", r, g, b);
}

void displayOptions() {
    printf("\n=== C Color Code Converter ===\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Exit\n");
    printf("=============================\n");
    printf("Choose an option (1-3): ");
}

void rgbToHexConversion() {
    int r, g, b;
    char hex[8];

    printf("Enter R (0-255): ");
    scanf("%d", &r);
    printf("Enter G (0-255): ");
    scanf("%d", &g);
    printf("Enter B (0-255): ");
    scanf("%d", &b);
    
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Error: Enter values between 0 and 255 for RGB.\n");
        return;
    }

    rgbToHex(r, g, b, hex);
    printf("Hex Code: %s\n", hex);
}

void hexToRgbConversion() {
    char hex[8];
    int r, g, b;

    printf("Enter Hex Code (e.g., #FF5733): ");
    scanf("%s", hex);

    if (hex[0] != '#' || (sscanf(hex, "#%02x%02x%02x", &r, &g, &b) != 3)) {
        printf("Error: Invalid Hex Code format.\n");
        return;
    }

    printf("RGB Value: R: %d, G: %d, B: %d\n", r, g, b);
}

int main() {
    int option;

    do {
        displayOptions();
        scanf("%d", &option);

        switch (option) {
            case 1:
                rgbToHexConversion();
                break;
            case 2:
                hexToRgbConversion();
                break;
            case 3:
                printf("Exiting the Color Code Converter. Have a colorful day!\n");
                break;
            default:
                printf("Error: Invalid option. Please choose 1, 2, or 3.\n");
        }
    } while (option != 3);

    return 0;
}