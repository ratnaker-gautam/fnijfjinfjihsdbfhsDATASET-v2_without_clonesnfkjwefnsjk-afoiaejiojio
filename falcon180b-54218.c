//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void generateColorCode(int codeType);
void rgbToHex(int r, int g, int b);
void hexToRgb(char* hexCode);
void randomColor();

int main() {
    int choice;

    printf("Welcome to the Color Code Converter!\n");
    printf("Please choose an option:\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Generate a random color code\n");
    printf("4. Exit\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter the red value (0-255): ");
            int red = scanf("%d", &red);
            printf("Enter the green value (0-255): ");
            int green = scanf("%d", &green);
            printf("Enter the blue value (0-255): ");
            int blue = scanf("%d", &blue);

            rgbToHex(red, green, blue);

            break;
        case 2:
            char hexCode[7];

            printf("Enter the hex code: ");
            scanf("%s", hexCode);

            hexToRgb(hexCode);

            break;
        case 3:
            randomColor();

            break;
        case 4:
            printf("Exiting program...\n");

            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}

// Function to generate a random color code in RGB format
void randomColor() {
    int red = rand() % 256;
    int green = rand() % 256;
    int blue = rand() % 256;

    printf("Random color code (RGB): %d, %d, %d\n", red, green, blue);
}

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b) {
    char hexCode[7];

    sprintf(hexCode, "#%02X%02X%02X", r, g, b);

    printf("Hex code: %s\n", hexCode);
}

// Function to convert Hex to RGB
void hexToRgb(char* hexCode) {
    int red, green, blue;

    sscanf(hexCode, "#%02x%02x%02x", &red, &green, &blue);

    printf("RGB code: %d, %d, %d\n", red, green, blue);
}