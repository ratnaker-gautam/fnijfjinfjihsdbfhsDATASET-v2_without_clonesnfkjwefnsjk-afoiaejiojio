//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char *hex);
void hexToRgb(const char *hex, int *r, int *g, int *b);
void displayMenu();
void performConversion(int choice);

int main() {
    int choice;
    do {
        displayMenu();
        printf("Enter your choice (1-3, 0 to exit): ");
        scanf("%d", &choice);
        performConversion(choice);
    } while (choice != 0);

    printf("Exiting the program. Goodbye!\n");
    return 0;
}

void displayMenu() {
    printf("\n--- Color Code Converter ---\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Information and Example\n");
    printf("0. Exit\n");
}

void performConversion(int choice) {
    if (choice == 1) {
        int r, g, b;
        char hex[8];
        printf("Enter RGB values (0-255) separated by spaces (r g b): ");
        scanf("%d %d %d", &r, &g, &b);
        if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
            printf("Invalid RGB values. Please enter values between 0 and 255.\n");
            return;
        }
        rgbToHex(r, g, b, hex);
        printf("HEX value: %s\n", hex);
    } else if (choice == 2) {
        char hex[8];
        int r, g, b;
        printf("Enter HEX value (e.g., #1A2B3C): ");
        scanf("%s", hex);
        hexToRgb(hex, &r, &g, &b);
        printf("RGB value: %d, %d, %d\n", r, g, b);
    } else if (choice == 3) {
        printf("\n--- Color Code Converter ---\n");
        printf("This program allows you to convert RGB color values to HEX format and vice versa.\n");
        printf("For example:\n");
        printf("- To convert RGB (255, 0, 0) to HEX, you would enter:\n");
        printf("  1\n255 0 0\n");
        printf("  This will give you #FF0000.\n");
        printf("- To convert HEX #00FF00 to RGB, you would enter:\n");
        printf("  2\n#00FF00\n");
        printf("  This will give you RGB (0, 255, 0).\n");
    } else if (choice != 0) {
        printf("Invalid choice! Please select a valid option.\n");
    }
}

void rgbToHex(int r, int g, int b, char *hex) {
    snprintf(hex, 8, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        sscanf(hex + 1, "%02X%02X%02X", r, g, b);
    } else {
        printf("Invalid HEX format. Please include '#' at the beginning.\n");
    }
}