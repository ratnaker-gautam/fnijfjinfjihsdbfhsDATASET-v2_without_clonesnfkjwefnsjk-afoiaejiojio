//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    if (hexColor[0] == '#') {
        hexColor++;
    }
    sscanf(hexColor, "%2x%2x%2x", r, g, b);
}

void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

void displayMenu() {
    printf("Color Code Converter\n");
    printf("=====================\n");
    printf("1. Convert HEX to RGB\n");
    printf("2. Convert RGB to HEX\n");
    printf("3. Exit\n");
    printf("=====================\n");
}

void convertHexToRgb() {
    char hexColor[8];
    int r, g, b;
    
    printf("Enter HEX Color Code (e.g. #FF5733 or FF5733): ");
    scanf("%s", hexColor);
    
    hexToRgb(hexColor, &r, &g, &b);
    printf("RGB Color Code: (%d, %d, %d)\n", r, g, b);
}

void convertRgbToHex() {
    int r, g, b;
    char hexColor[8];

    printf("Enter RGB Color Code (e.g. 255 87 51): ");
    if(scanf("%d %d %d", &r, &g, &b) != 3 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Invalid RGB values! Please enter values between 0 and 255.\n");
        return;
    }
    
    rgbToHex(r, g, b, hexColor);
    printf("HEX Color Code: %s\n", hexColor);
}

int main() {
    int choice;
    
    do {
        displayMenu();
        printf("Select an option: ");
        if(scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while(getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                convertHexToRgb();
                break;
            case 2:
                convertRgbToHex();
                break;
            case 3:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select (1, 2, or 3).\n");
                break;
        }
    } while (choice != 3);
    
    return 0;
}