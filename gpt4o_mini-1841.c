//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define RGB_MAX 255

typedef struct {
    int r;
    int g;
    int b;
} RGB;

void convertHexToRGB(const char *hex, RGB *rgb) {
    if (hex[0] == '#') {
        hex++;
    }
    
    if (strlen(hex) != 6) {
        fprintf(stderr, "Invalid hex color format. Must be a 6-digit hex code.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 6; i++) {
        if (!isxdigit(hex[i])) {
            fprintf(stderr, "Invalid character in hex color code: %c\n", hex[i]);
            exit(EXIT_FAILURE);
        }
    }

    sscanf(hex, "%2x%2x%2x", &rgb->r, &rgb->g, &rgb->b);
}

void convertRGBToHex(const RGB *rgb, char *hex) {
    if (rgb->r < 0 || rgb->r > RGB_MAX ||
        rgb->g < 0 || rgb->g > RGB_MAX ||
        rgb->b < 0 || rgb->b > RGB_MAX) {
        fprintf(stderr, "RGB values must be in the range 0-255.\n");
        exit(EXIT_FAILURE);
    }

    sprintf(hex, "#%02X%02X%02X", rgb->r, rgb->g, rgb->b);
}

void printMenu() {
    printf("Color Code Converter\n");
    printf("1. Convert Hex to RGB\n");
    printf("2. Convert RGB to Hex\n");
    printf("3. Exit\n");
}

int main() {
    int choice;
    RGB rgb;
    char hex[8];

    while (1) {
        printMenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid input. Please enter a number.\n");
            // Clear the input buffer
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                {
                    printf("Enter hex color code (e.g., #FFFFFF): ");
                    char hexInput[8];
                    scanf("%7s", hexInput);
                    convertHexToRGB(hexInput, &rgb);
                    printf("RGB Value: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
                }
                break;
            case 2:
                {
                    printf("Enter RGB values (e.g., 255 255 255): ");
                    if (scanf("%d %d %d", &rgb.r, &rgb.g, &rgb.b) != 3) {
                        fprintf(stderr, "Invalid input. Please enter three integers.\n");
                        continue;
                    }
                    convertRGBToHex(&rgb, hex);
                    printf("Hex Color Code: %s\n", hex);
                }
                break;
            case 3:
                printf("Exiting program.\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}