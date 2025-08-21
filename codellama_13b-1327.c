//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RGB_MAX 255

// Define a struct to represent a color
typedef struct {
    int r;
    int g;
    int b;
} Color;

// Define a function to convert a color from RGB to HEX
void rgbToHex(Color color, char* hex) {
    sprintf(hex, "#%02X%02X%02X", color.r, color.g, color.b);
}

// Define a function to convert a color from HEX to RGB
void hexToRgb(char* hex, Color* color) {
    color->r = (int) strtol(hex + 1, NULL, 16);
    color->g = (int) strtol(hex + 3, NULL, 16);
    color->b = (int) strtol(hex + 5, NULL, 16);
}

// Define a function to convert a color from RGB to HSV
void rgbToHsv(Color color, float* hsv) {
    float r = (float) color.r / RGB_MAX;
    float g = (float) color.g / RGB_MAX;
    float b = (float) color.b / RGB_MAX;
    float max = fmaxf(fmaxf(r, g), b);
    float min = fminf(fminf(r, g), b);
    float diff = max - min;
    float h = 0;
    float s = 0;
    float v = max;
    if (diff != 0) {
        s = diff / max;
        if (r == max) {
            h = (g - b) / diff;
        } else if (g == max) {
            h = 2 + (b - r) / diff;
        } else {
            h = 4 + (r - g) / diff;
        }
        h *= 60;
        if (h < 0) {
            h += 360;
        }
    }
    hsv[0] = h;
    hsv[1] = s;
    hsv[2] = v;
}

// Define a function to convert a color from HSV to RGB
void hsvToRgb(float* hsv, Color* color) {
    float h = hsv[0];
    float s = hsv[1];
    float v = hsv[2];
    float c = v * s;
    float x = c * (1 - fabs(fmodf(h / 60, 2) - 1));
    float m = v - c;
    float r = 0;
    float g = 0;
    float b = 0;
    if (h < 60) {
        r = c;
        g = x;
        b = 0;
    } else if (h < 120) {
        r = x;
        g = c;
        b = 0;
    } else if (h < 180) {
        r = 0;
        g = c;
        b = x;
    } else if (h < 240) {
        r = 0;
        g = x;
        b = c;
    } else if (h < 300) {
        r = x;
        g = 0;
        b = c;
    } else {
        r = c;
        g = 0;
        b = x;
    }
    color->r = (int) (RGB_MAX * (r + m));
    color->g = (int) (RGB_MAX * (g + m));
    color->b = (int) (RGB_MAX * (b + m));
}

int main() {
    Color color = { 255, 0, 0 }; // Red
    char hex[8];
    rgbToHex(color, hex);
    printf("HEX: %s\n", hex);

    float hsv[3];
    rgbToHsv(color, hsv);
    printf("HSV: %.2f %.2f %.2f\n", hsv[0], hsv[1], hsv[2]);

    Color newColor;
    hsvToRgb(hsv, &newColor);
    printf("RGB: %d %d %d\n", newColor.r, newColor.g, newColor.b);

    return 0;
}