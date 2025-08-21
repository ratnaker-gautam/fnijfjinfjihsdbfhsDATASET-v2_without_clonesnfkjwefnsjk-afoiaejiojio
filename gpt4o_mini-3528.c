//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to HEX
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert HEX to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++;
    }
    sscanf(hex, "%02X%02X%02X", r, g, b);
}

// Function to convert RGB to HSL
void rgbToHsl(int r, int g, int b, float *h, float *s, float *l) {
    float rf = r / 255.0, gf = g / 255.0, bf = b / 255.0;
    float max = fmaxf(fmaxf(rf, gf), bf);
    float min = fminf(fminf(rf, gf), bf);
    float delta = max - min;
    
    // Lightness
    *l = (max + min) / 2;
    
    // Saturation
    if (delta == 0) {
        *s = 0;
        *h = 0; // Undefined hue
    } else {
        *s = (max == 0 || min == 1) ? 0 : (max - *l) / fminf(*l, 1 - *l);
        
        // Hue
        if (max == rf) {
            *h = fmodf((gf - bf) / delta, 6);
        } else if (max == gf) {
            *h = (bf - rf) / delta + 2;
        } else {
            *h = (rf - gf) / delta + 4;
        }
        *h *= 60;
        if (*h < 0) *h += 360;
    }
}

// Function to convert HSL to RGB
void hslToRgb(float h, float s, float l, int *r, int *g, int *b) {
    float c = (1 - fabs(2 * l - 1)) * s;
    float x = c * (1 - fabs(fmodf(h / 60, 2) - 1));
    float m = l - c / 2;
    float r1, g1, b1;

    if (h < 60) {
        r1 = c; g1 = x; b1 = 0;
    } else if (h < 120) {
        r1 = x; g1 = c; b1 = 0;
    } else if (h < 180) {
        r1 = 0; g1 = c; b1 = x;
    } else if (h < 240) {
        r1 = 0; g1 = x; b1 = c;
    } else if (h < 300) {
        r1 = x; g1 = 0; b1 = c;
    } else {
        r1 = c; g1 = 0; b1 = x;
    }

    *r = (int)((r1 + m) * 255);
    *g = (int)((g1 + m) * 255);
    *b = (int)((b1 + m) * 255);
}

// Main function
int main() {
    int choice;
    printf("Color Code Converter\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("3. Convert RGB to HSL\n");
    printf("4. Convert HSL to RGB\n");
    printf("Enter your choice (1-4): ");
    scanf("%d", &choice);

    if (choice == 1) {
        int r, g, b;
        char hex[8];
        printf("Enter RGB values (r g b): ");
        scanf("%d %d %d", &r, &g, &b);
        rgbToHex(r, g, b, hex);
        printf("HEX: %s\n", hex);
    } else if (choice == 2) {
        char hex[8];
        int r, g, b;
        printf("Enter HEX value: ");
        scanf("%s", hex);
        hexToRgb(hex, &r, &g, &b);
        printf("RGB: (%d, %d, %d)\n", r, g, b);
    } else if (choice == 3) {
        int r, g, b;
        float h, s, l;
        printf("Enter RGB values (r g b): ");
        scanf("%d %d %d", &r, &g, &b);
        rgbToHsl(r, g, b, &h, &s, &l);
        printf("HSL: (%.2f, %.2f, %.2f)\n", h, s, l);
    } else if (choice == 4) {
        float h, s, l;
        int r, g, b;
        printf("Enter HSL values (h s l): ");
        scanf("%f %f %f", &h, &s, &l);
        hslToRgb(h, s, l, &r, &g, &b);
        printf("RGB: (%d, %d, %d)\n", r, g, b);
    } else {
        printf("Invalid choice. Please select from 1 to 4.\n");
    }

    return 0;
}