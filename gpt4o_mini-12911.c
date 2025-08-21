//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Function Declarations
void rgbToHex(int r, int g, int b, char *hexCode);
void hexToRgb(const char *hexCode, int *r, int *g, int *b);
void printMenu();
void processChoice(int choice);

int main() {
    int userChoice;

    while (1) {
        printMenu();
        printf("Enter your choice (1-3): ");
        scanf("%d", &userChoice);
        processChoice(userChoice);
    }

    return 0;
}

// Function to print the menu
void printMenu() {
    printf("\nColor Code Converter\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");
}

// Function to process user choice
void processChoice(int choice) {
    switch (choice) {
        case 1: {
            int r, g, b;
            char hexCode[8];
            printf("Enter RGB values (0-255): \n");
            printf("Red: ");
            scanf("%d", &r);
            printf("Green: ");
            scanf("%d", &g);
            printf("Blue: ");
            scanf("%d", &b);
            if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
                printf("Error: RGB values must be in range 0-255.\n");
                break;
            }
            rgbToHex(r, g, b, hexCode);
            printf("HEX Code: %s\n", hexCode);
            break;
        }
        case 2: {
            char hexCode[8];
            int r, g, b;
            printf("Enter HEX code (e.g., #FF5733): ");
            scanf("%s", hexCode);
            hexToRgb(hexCode, &r, &g, &b);
            printf("RGB Values: R: %d, G: %d, B: %d\n", r, g, b);
            break;
        }
        case 3:
            printf("Exiting the program...\n");
            exit(0);
        default:
            printf("Invalid option! Please choose again.\n");
    }
}

// Function to convert RGB to HEX
void rgbToHex(int r, int g, int b, char *hexCode) {
    sprintf(hexCode, "#%02X%02X%02X", r, g, b);
}

// Function to convert HEX to RGB
void hexToRgb(const char *hexCode, int *r, int *g, int *b) {
    // Assumes hex format starts with '#'
    if (hexCode[0] == '#') {
        sscanf(hexCode + 1, "%2X%2X%2X", r, g, b);
    } else {
        printf("Error: Invalid HEX format. It should start with '#'.\n");
    }
}