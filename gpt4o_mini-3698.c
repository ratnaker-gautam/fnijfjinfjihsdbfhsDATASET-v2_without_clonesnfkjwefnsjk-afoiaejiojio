//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int r, g, b;
} RGB;

typedef struct {
    float h, s, l;
} HSL;

typedef struct {
    char hex[7];
} HEX;

// Function declarations
void rgbToHex(RGB rgb, HEX *hex);
void hexToRgb(HEX hex, RGB *rgb);
void rgbToHsl(RGB rgb, HSL *hsl);
void hslToRgb(HSL hsl, RGB *rgb);
void displayMenu();
void getRGBInput(RGB *rgb);
void getHexInput(HEX *hex);
void getHSLInput(HSL *hsl);
void convertRGBToHex();
void convertHexToRGB();
void convertRGBToHSL();
void convertHSLToRGB();

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                convertRGBToHex();
                break;
            case 2:
                convertHexToRGB();
                break;
            case 3:
                convertRGBToHSL();
                break;
            case 4:
                convertHSLToRGB();
                break;
            case 5:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\nColor Code Converter:\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. RGB to HSL\n");
    printf("4. HSL to RGB\n");
    printf("5. Exit\n");
}

void getRGBInput(RGB *rgb) {
    printf("Enter R (0-255): ");
    scanf("%d", &rgb->r);
    printf("Enter G (0-255): ");
    scanf("%d", &rgb->g);
    printf("Enter B (0-255): ");
    scanf("%d", &rgb->b);
}

void getHexInput(HEX *hex) {
    printf("Enter Hex Color Code (e.g., #1A2B3C): ");
    scanf("%6s", hex->hex);
}

void getHSLInput(HSL *hsl) {
    printf("Enter H (0-360): ");
    scanf("%f", &hsl->h);
    printf("Enter S (0.0-1.0): ");
    scanf("%f", &hsl->s);
    printf("Enter L (0.0-1.0): ");
    scanf("%f", &hsl->l);
}

void rgbToHex(RGB rgb, HEX *hex) {
    snprintf(hex->hex, sizeof(hex->hex), "#%02X%02X%02X", rgb.r, rgb.g, rgb.b);
}

void hexToRgb(HEX hex, RGB *rgb) {
    sscanf(hex.hex, "#%02X%02X%02X", &rgb->r, &rgb->g, &rgb->b);
}

void rgbToHsl(RGB rgb, HSL *hsl) {
    float r = rgb.r / 255.0;
    float g = rgb.g / 255.0;
    float b = rgb.b / 255.0;
    
    float max = fmaxf(r, fmaxf(g, b));
    float min = fminf(r, fminf(g, b));
    float h, s, l = (max + min) / 2;

    if (max == min) {
        h = s = 0; // achromatic
    } else {
        float d = max - min;
        s = l > 0.5 ? d / (2 - max - min) : d / (max + min);
        if (max == r) {
            h = (g - b) / d + (g < b ? 6 : 0);
        } else if (max == g) {
            h = (b - r) / d + 2;
        } else {
            h = (r - g) / d + 4;
        }
        h /= 6;
    }

    hsl->h = h * 360;
    hsl->s = s;
    hsl->l = l;
}

void hslToRgb(HSL hsl, RGB *rgb) {
    float r, g, b;
    float c = (1 - fabs(2 * hsl.l - 1)) * hsl.s;
    float x = c * (1 - fabs(fmod(hsl.h / 60.0, 2) - 1));
    float m = hsl.l - c / 2;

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

    rgb->r = (r + m) * 255;
    rgb->g = (g + m) * 255;
    rgb->b = (b + m) * 255;
}

void convertRGBToHex() {
    RGB rgb;
    HEX hex;

    getRGBInput(&rgb);
    rgbToHex(rgb, &hex);
    printf("HEX Color Code: %s\n", hex.hex);
}

void convertHexToRGB() {
    HEX hex;
    RGB rgb;

    getHexInput(&hex);
    hexToRgb(hex, &rgb);
    printf("RGB Color Code: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
}

void convertRGBToHSL() {
    RGB rgb;
    HSL hsl;

    getRGBInput(&rgb);
    rgbToHsl(rgb, &hsl);
    printf("HSL Color Code: (%.2f, %.2f, %.2f)\n", hsl.h, hsl.s, hsl.l);
}

void convertHSLToRGB() {
    HSL hsl;
    RGB rgb;

    getHSLInput(&hsl);
    hslToRgb(hsl, &rgb);
    printf("RGB Color Code: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
}