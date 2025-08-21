//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

void convertRGBtoHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void convertHexToRGB(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex, "#%02x%02x%02x", r, g, b) != 3) {
        fprintf(stderr, "Invalid HEX color format!\n");
        exit(EXIT_FAILURE);
    }
}

void displayMenu() {
    printf("Color Code Converter:\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");
    printf("Please choose an option: ");
}

void handleRGBToHex() {
    int r, g, b;
    char hex[8];

    printf("Enter Red value (0-255): ");
    scanf("%d", &r);
    printf("Enter Green value (0-255): ");
    scanf("%d", &g);
    printf("Enter Blue value (0-255): ");
    scanf("%d", &b);

    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        fprintf(stderr, "RGB values must be between 0 and 255!\n");
        return;
    }

    convertRGBtoHex(r, g, b, hex);
    printf("The HEX representation is: %s\n", hex);
}

void handleHexToRGB() {
    char hex[8];
    int r, g, b;

    printf("Enter HEX value (e.g., #FFFFFF): ");
    scanf("%s", hex);

    convertHexToRGB(hex, &r, &g, &b);
    printf("The RGB representation is: (%d, %d, %d)\n", r, g, b);
}

int main() {
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                handleRGBToHex();
                break;
            case 2:
                handleHexToRGB();
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(EXIT_SUCCESS);
            default:
                fprintf(stderr, "Invalid choice! Please try again.\n");
        }
    }

    return 0;
}