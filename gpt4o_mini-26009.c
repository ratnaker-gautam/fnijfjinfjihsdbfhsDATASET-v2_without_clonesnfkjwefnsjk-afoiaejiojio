//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

void hexToRgb(char *hex, int *r, int *g, int *b) {
    // Skip the '#' character
    if (hex[0] == '#') {
        hex++;
    }
    
    // Convert hex values to decimal RGB values
    sscanf(hex, "%2x%2x%2x", r, g, b);
}

void rgbToHex(int r, int g, int b, char *hex) {
    // Format RGB values into hex string
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void displayMenu() {
    printf("\n--- Color Code Converter ---\n");
    printf("1. Convert Hex to RGB\n");
    printf("2. Convert RGB to Hex\n");
    printf("3. Exit\n");
    printf("---------------------------\n");
    printf("Choose an option: ");
}

void convertHexToRgb() {
    char hex[8];
    int r, g, b;

    printf("Enter Hex value (e.g., #ff5733): ");
    scanf("%s", hex);
    hexToRgb(hex, &r, &g, &b);
    printf("RGB: (%d, %d, %d)\n", r, g, b);
}

void convertRgbToHex() {
    int r, g, b;
    char hex[8];

    printf("Enter Red value (0-255): ");
    scanf("%d", &r);
    printf("Enter Green value (0-255): ");
    scanf("%d", &g);
    printf("Enter Blue value (0-255): ");
    scanf("%d", &b);

    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Error: RGB values must be between 0 and 255.\n");
        return;
    }

    rgbToHex(r, g, b, hex);
    printf("Hex: %s\n", hex);
}

int main() {
    int option;
    
    while (1) {
        displayMenu();
        scanf("%d", &option);
        
        switch (option) {
            case 1:
                convertHexToRgb();
                break;
            case 2:
                convertRgbToHex();
                break;
            case 3:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    }
    
    return 0;
}