//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: mind-bending
#include <stdio.h>

// Function to convert RGB color code to hexadecimal format
void rgbToHex(int r, int g, int b, char hex[7]) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal color code to RGB format
void hexToRgb(char hex[7], int *r, int *g, int *b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

int main() {
    int choice;

    // Display menu options
    printf("Color Code Converter\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");

    // Get user choice
    scanf("%d", &choice);

    // Convert RGB to Hex
    if (choice == 1) {
        int r, g, b;

        // Get RGB values from user
        printf("Enter RGB values (R G B): ");
        scanf("%d %d %d", &r, &g, &b);

        // Convert RGB to Hex
        char hex[7];
        rgbToHex(r, g, b, hex);

        // Display result
        printf("Hexadecimal color code: %s\n", hex);
    }

    // Convert Hex to RGB
    else if (choice == 2) {
        char hex[7];

        // Get hexadecimal color code from user
        printf("Enter hexadecimal color code (#RRGGBB): ");
        scanf("%s", hex);

        // Convert Hex to RGB
        int r, g, b;
        hexToRgb(hex, &r, &g, &b);

        // Display result
        printf("RGB color code: (%d, %d, %d)\n", r, g, b);
    }

    // Exit program
    else if (choice == 3) {
        printf("Exiting program...\n");
    }

    else {
        printf("Invalid choice! Please try again.\n");
    }

    return 0;
}