//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++;
    }
    sscanf(hex, "%02x%02x%02x", r, g, b);
}

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void displayColor(int r, int g, int b) {
    printf("\033[48;2;%d;%d;%dm", r, g, b); // Set terminal background color
    printf(" Color: #%02x%02x%02x ", r, g, b);
    printf("\033[0m\n"); // Reset terminal color
}

void printMenu() {
    printf("\nColor Code Converter\n");
    printf("1. Hexadecimal to RGB\n");
    printf("2. RGB to Hexadecimal\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    char hex[8]; // Color storage for hex, max 7 characters + null
    int r, g, b;

    while (1) {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter hex color code (e.g., #ff5733): ");
                scanf("%s", hex);
                hexToRgb(hex, &r, &g, &b);
                printf("RGB: (%d, %d, %d)\n", r, g, b);
                displayColor(r, g, b);
                break;

            case 2:
                printf("Enter RGB values (0-255) separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Error: RGB values must be between 0 and 255.\n");
                } else {
                    rgbToHex(r, g, b, hex);
                    printf("Hexadecimal: %s\n", hex);
                    displayColor(r, g, b);
                }
                break;

            case 3:
                printf("Exiting. Thank you for using the Color Code Converter!\n");
                exit(0);
                break;

            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }

    return 0;
}