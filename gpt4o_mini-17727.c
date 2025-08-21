//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void decimalToHex(int decimal, char hex[]) {
    sprintf(hex, "#%02X%02X%02X", (decimal >> 16) & 0xFF, (decimal >> 8) & 0xFF, decimal & 0xFF);
}

void hexToDecimal(const char *hex, int *decimal) {
    int r, g, b;
    sscanf(hex, "#%02X%02X%02X", &r, &g, &b);
    *decimal = (r << 16) + (g << 8) + b;
}

void rgbToHex(int r, int g, int b, char hex[]) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

void displayMenu() {
    printf("=======================================\n");
    printf("          C Color Code Converter       \n");
    printf("=======================================\n");
    printf("1. Convert Decimal to HEX\n");
    printf("2. Convert HEX to Decimal\n");
    printf("3. Convert RGB to HEX\n");
    printf("4. Convert HEX to RGB\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    char hex[8];
    int decimal;
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter decimal color value (0xRRGGBB): ");
                scanf("%d", &decimal);
                decimalToHex(decimal, hex);
                printf("Hexadecimal: %s\n", hex);
                break;
            case 2:
                printf("Enter HEX color code (e.g., #RRGGBB): ");
                scanf("%s", hex);
                hexToDecimal(hex, &decimal);
                printf("Decimal: %d\n", decimal);
                break;
            case 3:
                printf("Enter RGB values:\n");
                printf("Red (0-255): ");
                scanf("%d", &r);
                printf("Green (0-255): ");
                scanf("%d", &g);
                printf("Blue (0-255): ");
                scanf("%d", &b);
                rgbToHex(r, g, b, hex);
                printf("Hexadecimal: %s\n", hex);
                break;
            case 4:
                printf("Enter HEX color code (e.g., #RRGGBB): ");
                scanf("%s", hex);
                hexToRgb(hex, &r, &g, &b);
                printf("RGB: (%d, %d, %d)\n", r, g, b);
                break;
            case 5:
                printf("Exiting the Color Code Converter. Stay colorful!\n");
                exit(0);
            default:
                printf("Invalid option! Please choose a valid option.\n");
        }

        printf("=======================================\n");
    }

    return 0;
}