//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 7  // Length of a hex color code including '#'
#define RGB_MAX 255       // Max value for RGB

// Function Prototypes
void rgbToHex(int r, int g, int b, char hexOutput[]);
void hexToRgb(char hexInput[], int *r, int *g, int *b);
void printMenu();
void performConversion();

// Main Function
int main() {
    performConversion();
    return 0;
}

// Function to perform the color conversion
void performConversion() {
    int choice;

    do {
        printMenu();
        printf("Enter your choice (1 or 2): ");
        scanf("%d", &choice);

        if (choice == 1) {
            int r, g, b;
            char hexOutput[MAX_HEX_LENGTH];

            printf("Enter RGB values (0-255):\n");
            printf("R: ");
            scanf("%d", &r);
            printf("G: ");
            scanf("%d", &g);
            printf("B: ");
            scanf("%d", &b);

            // Validate RGB range
            if (r < 0 || r > RGB_MAX || g < 0 || g > RGB_MAX || b < 0 || b > RGB_MAX) {
                printf("Error: RGB values must be between 0 and 255.\n");
                continue;
            }

            rgbToHex(r, g, b, hexOutput);
            printf("Hexadecimal code: %s\n\n", hexOutput);

        } else if (choice == 2) {
            char hexInput[MAX_HEX_LENGTH], hexWithoutHash[MAX_HEX_LENGTH - 1];
            int r, g, b;

            printf("Enter Hexadecimal color code (e.g., #FF5733): ");
            scanf("%s", hexInput);

            // Validate hex code length and structure
            if (hexInput[0] != '#' || strlen(hexInput) != 7) {
                printf("Error: Please enter a valid hex code starting with '#' and 6 hex digits.\n");
                continue;
            }

            strncpy(hexWithoutHash, hexInput + 1, 6);
            hexWithoutHash[6] = '\0'; // Null-terminate the string

            hexToRgb(hexWithoutHash, &r, &g, &b);
            printf("RGB values: R: %d, G: %d, B: %d\n\n", r, g, b);
        }

    } while (choice != 0);
}

// Function to print the menu
void printMenu() {
    printf("----- Color Code Converter -----\n");
    printf("1. RGB to Hexadecimal\n");
    printf("2. Hexadecimal to RGB\n");
    printf("0. Exit\n");
}

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char hexOutput[]) {
    sprintf(hexOutput, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
void hexToRgb(char hexInput[], int *r, int *g, int *b) {
    sscanf(hexInput, "%2X%2X%2X", r, g, b);
}