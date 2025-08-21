//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COLOR_LENGTH 20

typedef struct {
    int r, g, b;
} RGB;

typedef struct {
    float h, s, l;
} HSL;

void rgbToHex(RGB color, char hex[MAX_COLOR_LENGTH]) {
    snprintf(hex, MAX_COLOR_LENGTH, "#%02X%02X%02X", color.r, color.g, color.b);
}

void hexToRgb(const char *hex, RGB *color) {
    if (hex[0] == '#') {
        hex++;
    }
    sscanf(hex, "%2X%2X%2X", &color->r, &color->g, &color->b);
}

void rgbToHsl(RGB color, HSL *hsl) {
    float r = color.r / 255.0;
    float g = color.g / 255.0;
    float b = color.b / 255.0;
    float max = fmax(fmax(r, g), b);
    float min = fmin(fmin(r, g), b);
    float delta = max - min;

    hsl->l = (max + min) / 2;

    if (delta == 0) {
        hsl->h = 0;
        hsl->s = 0;
    } else {
        if (max == r) {
            hsl->h = fmod(((g - b) / delta), 6);
        } else if (max == g) {
            hsl->h = ((b - r) / delta) + 2;
        } else {
            hsl->h = ((r - g) / delta) + 4;
        }
        hsl->h *= 60;
        if (hsl->h < 0) hsl->h += 360;

        hsl->s = delta / (1 - fabs(2 * hsl->l - 1));
    }
}

void hslToRgb(HSL hsl, RGB *color) {
    float c = (1 - fabs(2 * hsl.l - 1)) * hsl.s;
    float x = c * (1 - fabs(fmod(hsl.h / 60, 2) - 1));
    float m = hsl.l - c / 2;

    float r, g, b;
    if (hsl.h < 60) {
        r = c; g = x; b = 0;
    } else if (hsl.h < 120) {
        r = x; g = c; b = 0;
    } else if (hsl.h < 180) {
        r = 0; g = c; b = x;
    } else if (hsl.h < 240) {
        r = 0; g = x; b = c;
    } else if (hsl.h < 300) {
        r = x; g = 0; b = c;
    } else {
        r = c; g = 0; b = x;
    }

    color->r = (r + m) * 255;
    color->g = (g + m) * 255;
    color->b = (b + m) * 255;
}

void displayMenu() {
    printf("Color Code Converter\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. RGB to HSL\n");
    printf("4. HSL to RGB\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int option;
    char hex[MAX_COLOR_LENGTH];
    RGB rgb;
    HSL hsl;

    while (1) {
        displayMenu();
        scanf("%d", &option);
        
        switch (option) {
            case 1: // RGB to HEX
                printf("Enter RGB values (r g b): ");
                scanf("%d %d %d", &(rgb.r), &(rgb.g), &(rgb.b));
                rgbToHex(rgb, hex);
                printf("HEX: %s\n", hex);
                break;
            case 2: // HEX to RGB
                printf("Enter HEX value: ");
                scanf("%s", hex);
                hexToRgb(hex, &rgb);
                printf("RGB: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
                break;
            case 3: // RGB to HSL
                printf("Enter RGB values (r g b): ");
                scanf("%d %d %d", &(rgb.r), &(rgb.g), &(rgb.b));
                rgbToHsl(rgb, &hsl);
                printf("HSL: (%.2f°, %.2f, %.2f)\n", hsl.h, hsl.s, hsl.l);
                break;
            case 4: // HSL to RGB
                printf("Enter HSL values (h s l): ");
                scanf("%f %f %f", &(hsl.h), &(hsl.s), &(hsl.l));
                hslToRgb(hsl, &rgb);
                printf("RGB: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
                break;
            case 5: // Exit
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
    return 0;
}