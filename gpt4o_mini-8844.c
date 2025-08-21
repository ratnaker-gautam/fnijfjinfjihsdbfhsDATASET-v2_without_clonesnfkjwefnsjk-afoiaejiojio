//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void hexToRgb(const char* hex, int* r, int* g, int* b) {
    if (hex[0] == '#') {
        hex++;
    }
    
    if (strlen(hex) != 6) {
        fprintf(stderr, "Error: Invalid hex string\n");
        exit(EXIT_FAILURE);
    }

    sscanf(hex, "%2x%2x%2x", r, g, b);
}

void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void displayMenu() {
    printf("\n--- Color Code Converter ---\n");
    printf("1. Convert Hex to RGB\n");
    printf("2. Convert RGB to Hex\n");
    printf("3. Exit\n");
    printf("---------------------------\n");
}

int main() {
    int choice;
    char hex[8]; // 6 characters + 1 '#' + 1 termination
    int r, g, b;

    do {
        displayMenu();
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter hex color code (e.g., #FF5733): ");
                scanf("%s", hex);
                hexToRgb(hex, &r, &g, &b);
                printf("RGB value: (%d, %d, %d)\n", r, g, b);
                break;

            case 2:
                printf("Enter RGB values (r g b): ");
                scanf("%d %d %d", &r, &g, &b);
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    fprintf(stderr, "Error: RGB values must be between 0 and 255.\n");
                    break;
                }
                sprintf(hex, "#%02x%02x%02x", r, g, b);
                printf("Hex color code: %s\n", hex);
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;

            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 3);

    return 0;
}