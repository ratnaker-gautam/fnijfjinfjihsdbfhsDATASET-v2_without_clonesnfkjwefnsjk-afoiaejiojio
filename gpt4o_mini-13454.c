//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

void displayMenu() {
    printf("Color Code Converter\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Exit\n");
    printf("Select an option: ");
}

int main() {
    int option, r, g, b;
    char hex[8]; // Buffer for hex code
    char continueChoice;

    do {
        displayMenu();
        scanf("%d", &option);

        switch(option) {
            case 1:
                printf("Enter RGB values (0-255) separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Invalid RGB values. Please enter values within the range of 0-255.\n");
                } else {
                    rgbToHex(r, g, b, hex);
                    printf("Hexadecimal: %s\n", hex);
                }
                break;

            case 2:
                printf("Enter Hexadecimal color code (e.g., #RRGGBB): ");
                scanf("%s", hex);
                if (hex[0] != '#' || strlen(hex) != 7) {
                    printf("Invalid Hex format. Please enter in the format #RRGGBB.\n");
                } else {
                    hexToRgb(hex, &r, &g, &b);
                    printf("RGB: (%d, %d, %d)\n", r, g, b);
                }
                break;

            case 3:
                printf("Exiting the program...\n");
                return 0;

            default:
                printf("Invalid option. Please select 1, 2, or 3.\n");
        }

        printf("Do you want to convert another color code? (y/n): ");
        scanf(" %c", &continueChoice);
    } while(continueChoice == 'y' || continueChoice == 'Y');

    printf("Thank you for using the Color Code Converter!\n");
    return 0;
}