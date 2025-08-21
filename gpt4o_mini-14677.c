//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex + 1, "%02X%02X%02X", r, g, b) != 3) {
        printf("Invalid hex format.\n");
        exit(EXIT_FAILURE);
    }
}

void printMenu() {
    printf("=== Color Code Converter ===\n");
    printf("1: Convert RGB to Hex\n");
    printf("2: Convert Hex to RGB\n");
    printf("3: Exit\n");
    printf("===========================\n");
}

int main() {
    int choice;
    int r, g, b;
    char hex[8];

    do {
        printMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter RGB values (0-255):\n");
                printf("R: ");
                scanf("%d", &r);
                printf("G: ");
                scanf("%d", &g);
                printf("B: ");
                scanf("%d", &b);

                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Error: RGB values must be in the range 0-255.\n");
                } else {
                    rgbToHex(r, g, b, hex);
                    printf("Hex value: %s\n", hex);
                }
                break;

            case 2:
                printf("Enter Hex value (e.g., #RRGGBB): ");
                scanf("%s", hex);

                if (hex[0] != '#' || (strlen(hex) != 7 && strlen(hex) != 4)) {
                    printf("Error: Invalid hex format.\n");
                } else {
                    if (strlen(hex) == 4) {
                        r = (hex[1] - '0') * 16;
                        g = (hex[2] - '0') * 16;
                        b = (hex[3] - '0') * 16;
                        
                        r += (hex[1] >= 'A') ? (hex[1] - 'A' + 10) : (hex[1] - '0');
                        g += (hex[2] >= 'A') ? (hex[2] - 'A' + 10) : (hex[2] - '0');
                        b += (hex[3] >= 'A') ? (hex[3] - 'A' + 10) : (hex[3] - '0');
                    } else {
                        hexToRgb(hex, &r, &g, &b);
                    }

                    if (r > 255 || g > 255 || b > 255) {
                        printf("Error: Hex conversion resulted in invalid RGB values.\n");
                    } else {
                        printf("RGB value: (%d, %d, %d)\n", r, g, b);
                    }
                }
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;

            default:
                printf("Error: Invalid choice. Please enter 1, 2, or 3.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}