//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 30
#define MAX_HEX_SIZE 8

typedef struct {
    int r;
    int g;
    int b;
} RGB;

typedef struct {
    char hex[MAX_HEX_SIZE];
} Hex;

void rgb_to_hex(RGB color, Hex *hexColor) {
    snprintf(hexColor->hex, MAX_HEX_SIZE, "#%02X%02X%02X", color.r, color.g, color.b);
}

void hex_to_rgb(const char *hexStr, RGB *color) {
    sscanf(hexStr + 1, "%02X%02X%02X", &color->r, &color->g, &color->b);
}

void print_menu() {
    printf("\n--- C Color Code Converter ---\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("3. Exit\n");
    printf("------------------------------\n");
}

void rgb_conversion() {
    RGB color;
    Hex hexColor;

    printf("\nEnter RGB values separated by space (r g b): ");
    scanf("%d %d %d", &color.r, &color.g, &color.b);

    // Clamp values
    if (color.r < 0) color.r = 0; if (color.r > 255) color.r = 255;
    if (color.g < 0) color.g = 0; if (color.g > 255) color.g = 255;
    if (color.b < 0) color.b = 0; if (color.b > 255) color.b = 255;

    rgb_to_hex(color, &hexColor);
    printf("HEX Color Code: %s\n", hexColor.hex);
}

void hex_conversion() {
    char hexInput[MAX_INPUT_SIZE];
    RGB color;

    printf("\nEnter HEX color code (e.g., #FF5733): ");
    scanf("%s", hexInput);

    if (strlen(hexInput) != 7 || hexInput[0] != '#') {
        printf("Invalid HEX format. Please use #RRGGBB format.\n");
        return;
    }

    hex_to_rgb(hexInput, &color);
    printf("RGB Color Code: (%d, %d, %d)\n", color.r, color.g, color.b);
}

int main() {
    int choice;

    while (1) {
        print_menu();
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                rgb_conversion();
                break;
            case 2:
                hex_conversion();
                break;
            case 3:
                printf("Exiting application. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice. Please enter a number between 1 and 3.\n");
        }
    }

    return 0;
}