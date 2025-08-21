//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_HEX 7
#define MAX_RGB 255

void printWelcomeMessage() {
    printf("=====================================\n");
    printf("       C Color Code Converter       \n");
    printf("=====================================\n");
    printf("  1. Convert Hex to RGB             \n");
    printf("  2. Convert RGB to Hex             \n");
    printf("  3. Exit                           \n");
    printf("=====================================\n");
}

int hexToRgb(const char *hex, int *r, int *g, int *b) {
    // Ensure valid hex format
    if (strlen(hex) != 7 || hex[0] != '#') {
        printf("Invalid Hex Color Code. Must be in format #RRGGBB.\n");
        return 0;
    }

    // Convert hex to RGB
    sscanf(hex + 1, "%2x%2x%2x", r, g, b);
    return 1;
}

void rgbToHex(int r, int g, int b, char *hex) {
    // Convert RGB to hex
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

int main() {
    int choice;
    char hex[MAX_HEX];
    int r, g, b;
    char hexOutput[MAX_HEX];

    while (1) {
        printWelcomeMessage();
        printf("Choose an option (1-3): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Hex Code (#RRGGBB): ");
                scanf("%s", hex);
                
                if (hexToRgb(hex, &r, &g, &b)) {
                    printf("RGB Color Code: (%d, %d, %d)\n", r, g, b);
                }
                break;
            case 2:
                printf("Enter RGB values (0-255) separated by spaces (R G B): ");
                scanf("%d %d %d", &r, &g, &b);

                if (r < 0 || r > MAX_RGB || g < 0 || g > MAX_RGB || b < 0 || b > MAX_RGB) {
                    printf("Invalid RGB values. Each value must be between 0 and 255.\n");
                    break;
                }

                rgbToHex(r, g, b, hexOutput);
                printf("Hex Color Code: %s\n", hexOutput);
                break;
            case 3:
                printf("Exiting the Color Converter. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please choose 1, 2, or 3.\n");
        }
        printf("\n"); // Print a newline for better readability
    }

    return 0;
}