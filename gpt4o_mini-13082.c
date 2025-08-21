//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_LENGTH 20

void hexToRGB(char *hex, int *r, int *g, int *b);
void rgbToHex(int r, int g, int b, char *hex);
void displayColor(int r, int g, int b);
void displayMenu();
void handleSelection(int selection);

int main() {
    int selection;

    while (1) {
        displayMenu();
        scanf("%d", &selection);
        if (selection == 0) {
            printf("Exiting the Color Code Converter. Farewell!\n");
            break;
        }
        handleSelection(selection);
    }

    return 0;
}

void displayMenu() {
    printf("\nWelcome to the Color Code Converter!\n");
    printf("Choose an option:\n");
    printf("1. Convert HEX to RGB\n");
    printf("2. Convert RGB to HEX\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

void handleSelection(int selection) {
    if (selection == 1) {
        char hex[MAX_LENGTH];
        int r, g, b;

        printf("Enter HEX color code (e.g. #AABBCC): ");
        scanf("%s", hex);

        hexToRGB(hex, &r, &g, &b);
        printf("RGB Color: (%d, %d, %d)\n", r, g, b);
        displayColor(r, g, b);
    } else if (selection == 2) {
        int r, g, b;
        char hex[MAX_LENGTH];

        printf("Enter RGB values (0-255) separated by spaces: ");
        scanf("%d %d %d", &r, &g, &b);

        if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
            printf("Invalid RGB values! Please ensure they are in the range 0-255.\n");
            return;
        }

        rgbToHex(r, g, b, hex);
        printf("HEX Color Code: %s\n", hex);
    } else {
        printf("Invalid selection! Please try again.\n");
    }
}

void hexToRGB(char *hex, int *r, int *g, int *b) {
    sscanf(hex, "#%02x%02x%02x", r, g, b);
}

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void displayColor(int r, int g, int b) {
    printf("Displaying the color:\n");
    printf("\033[48;2;%d;%d;%dm ", r, g, b);  // ANSI escape code for background color
    printf("\033[0m\n"); // Reset color
}