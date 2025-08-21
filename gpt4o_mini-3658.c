//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_HEX_LENGTH 7
#define MAX_RGB_VALUE 255

void hexToRGB(char hex[], int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++; // Skip the '#' character
    }

    sscanf(hex, "%02x%02x%02x", r, g, b);
}

void rgbToHex(int r, int g, int b, char hex[]) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void displayMenu() {
    printf("\nColor Code Converter\n");
    printf("1. Convert HEX to RGB\n");
    printf("2. Convert RGB to HEX\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

void getInputHex(char hex[]) {
    printf("Enter a HEX color code (e.g., #FF5733): ");
    scanf("%s", hex);
}

void getInputRGB(int *r, int *g, int *b) {
    printf("Enter RGB values (0-255) separated by spaces: ");
    scanf("%d %d %d", r, g, b);
}

void printRGB(int r, int g, int b) {
    printf("RGB: (%d, %d, %d)\n", r, g, b);
}

void printHex(char hex[]) {
    printf("HEX: %s\n", hex);
}

int main() {
    int choice;
    char hex[MAX_HEX_LENGTH];
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Convert HEX to RGB
                getInputHex(hex);
                hexToRGB(hex, &r, &g, &b);
                printRGB(r, g, b);
                break;
            case 2: // Convert RGB to HEX
                getInputRGB(&r, &g, &b);
                
                if (r < 0 || g < 0 || b < 0 || r > MAX_RGB_VALUE || g > MAX_RGB_VALUE || b > MAX_RGB_VALUE) {
                    printf("Error: RGB values must be between 0 and 255.\n");
                    break;
                }
                
                char hexResult[MAX_HEX_LENGTH];
                rgbToHex(r, g, b, hexResult);
                printHex(hexResult);
                break;
            case 3: // Exit
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}