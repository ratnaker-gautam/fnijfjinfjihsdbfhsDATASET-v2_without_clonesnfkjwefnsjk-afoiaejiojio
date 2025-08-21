//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEX_COLOR_LENGTH 7
#define RGB_COLOR_LENGTH 25

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] != '#' || strlen(hex) != HEX_COLOR_LENGTH) {
        fprintf(stderr, "Invalid hex color code\n");
        exit(EXIT_FAILURE);
    }
    
    sscanf(hex + 1, "%02x%02x%02x", r, g, b);
}

void rgbToHex(int r, int g, int b, char *hex) {
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        fprintf(stderr, "RGB values should be between 0 and 255\n");
        exit(EXIT_FAILURE);
    }
    
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void displayInstructions() {
    printf("Color Code Converter\n");
    printf("1. Convert HEX to RGB\n");
    printf("2. Convert RGB to HEX\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int option = 0;
    char hex[HEX_COLOR_LENGTH];
    int r, g, b;
    char hexResult[HEX_COLOR_LENGTH];
    
    while (1) {
        displayInstructions();
        if (scanf("%d", &option) != 1) {
            fprintf(stderr, "Failed to read option. Please enter a number.\n");
            continue;
        }

        switch (option) {
            case 1:
                printf("Enter HEX color code (format: #RRGGBB): ");
                scanf("%s", hex);
                hexToRgb(hex, &r, &g, &b);
                printf("RGB: (%d, %d, %d)\n", r, g, b);
                break;

            case 2:
                printf("Enter RGB values (0 - 255) separated by space: ");
                if (scanf("%d %d %d", &r, &g, &b) != 3) {
                    fprintf(stderr, "Failed to read RGB values. Please enter three numbers.\n");
                    continue;
                }
                rgbToHex(r, g, b, hexResult);
                printf("HEX: %s\n", hexResult);
                break;

            case 3:
                printf("Exiting...\n");
                exit(EXIT_SUCCESS);

            default:
                fprintf(stderr, "Invalid option. Please choose 1, 2, or 3.\n");
                break;
        }
    }

    return 0;
}