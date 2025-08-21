//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    if (hexColor[0] == '#') {
        sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
    } else {
        sscanf(hexColor, "%02X%02X%02X", r, g, b);
    }
}

void printMenu() {
    printf("Color Code Converter\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option (1-3): ");
}

int main() {
    int choice;
    
    while (1) {
        printMenu();
        scanf("%d", &choice);

        if (choice == 3) {
            printf("Exiting program...\n");
            break;
        }

        if (choice == 1) {
            int r, g, b;
            char hexColor[8];

            printf("Enter RGB values (0-255) separated by space: ");
            scanf("%d %d %d", &r, &g, &b);

            if(r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                printf("Invalid RGB values. Please enter values in the range 0-255.\n");
                continue;
            }

            rgbToHex(r, g, b, hexColor);
            printf("Hex Color Code: %s\n", hexColor);
        } 
        else if (choice == 2) {
            char hexColor[8];
            int r, g, b;

            printf("Enter Hex color code (e.g., #FFFFFF or FFFFFF): ");
            scanf("%s", hexColor);

            hexToRgb(hexColor, &r, &g, &b);
            printf("RGB Values: R: %d, G: %d, B: %d\n", r, g, b);
        } 
        else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}