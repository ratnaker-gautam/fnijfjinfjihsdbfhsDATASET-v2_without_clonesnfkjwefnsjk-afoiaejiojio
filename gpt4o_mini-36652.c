//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_INPUT 16

void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char* hex, int* r, int* g, int* b) {
    if (sscanf(hex + 1, "%02X%02X%02X", r, g, b) != 3) {
        printf("Invalid HEX format\n");
        exit(EXIT_FAILURE);
    }
}

void displayMenu() {
    printf("\n=== Color Code Converter ===\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");
    printf("============================\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    char hex[MAX_COLOR_INPUT];
    int r, g, b;

    while (1) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter RGB values (0-255) separated by space: ");
                if (scanf("%d %d %d", &r, &g, &b) != 3 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Invalid RGB values. Please ensure they are between 0 and 255.\n");
                    continue;
                }
                rgbToHex(r, g, b, hex);
                printf("HEX value: %s\n", hex);
                break;

            case 2:
                printf("Enter HEX value (e.g., #FFFFFF): ");
                scanf("%s", hex);
                if (hex[0] != '#' || strlen(hex) != 7) {
                    printf("Invalid HEX format. Use format: #RRGGBB\n");
                    continue;
                }
                hexToRgb(hex, &r, &g, &b);
                printf("RGB values: (%d, %d, %d)\n", r, g, b);
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(EXIT_SUCCESS);

            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }
    return 0;
}