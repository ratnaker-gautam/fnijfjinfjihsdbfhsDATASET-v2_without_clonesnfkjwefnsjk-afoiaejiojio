//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define RAD2DEG(x) ((x) * 180 / PI)
#define DEG2RAD(x) ((x) * PI / 180)

typedef struct {
    double r, g, b;
} rgb;

typedef struct {
    double h, s, v;
} hsv;

rgb hsv2rgb(hsv color) {
    double h = fmod(color.h, 360.0);
    double s = color.s;
    double v = color.v;

    double c = v * s;
    double x = c * (1 - fabs(fmod(h / 60.0, 2) - 1));
    double m = v - c;

    rgb result;
    if (h >= 0 && h < 60) {
        result.r = c;
        result.g = x;
        result.b = 0;
    } else if (h >= 60 && h < 120) {
        result.r = x;
        result.g = c;
        result.b = 0;
    } else if (h >= 120 && h < 180) {
        result.r = 0;
        result.g = c;
        result.b = x;
    } else if (h >= 180 && h < 240) {
        result.r = 0;
        result.g = x;
        result.b = c;
    } else if (h >= 240 && h < 300) {
        result.r = x;
        result.g = 0;
        result.b = c;
    } else {
        result.r = c;
        result.g = 0;
        result.b = x;
    }

    result.r = (result.r + m) * 255;
    result.g = (result.g + m) * 255;
    result.b = (result.b + m) * 255;

    return result;
}

hsv rgb2hsv(rgb color) {
    double r = color.r / 255.0;
    double g = color.g / 255.0;
    double b = color.b / 255.0;

    double max = fmax(fmax(r, g), b);
    double min = fmin(fmin(r, g), b);
    double delta = max - min;

    hsv result;
    if (max == min) {
        result.h = 0;
    } else if (max == r) {
        result.h = 60 * fmod((g - b) / delta, 6);
    } else if (max == g) {
        result.h = 60 * ((b - r) / delta + 2);
    } else {
        result.h = 60 * ((r - g) / delta + 4);
    }

    if (max == 0) {
        result.s = 0;
    } else {
        result.s = delta / max;
    }

    result.v = max;

    return result;
}

int main() {
    // Convert an RGB color to HSV
    rgb rgbColor = {255, 128, 0};
    hsv hsvColor = rgb2hsv(rgbColor);

    // Print the HSV color
    printf("HSV color: (%.2f, %.2f, %.2f)\n", hsvColor.h, hsvColor.s, hsvColor.v);

    // Convert the HSV color back to RGB
    rgb newRgbColor = hsv2rgb(hsvColor);

    // Print the new RGB color
    printf("New RGB color: #%02x%02x%02x\n", (int)newRgbColor.r, (int)newRgbColor.g, (int)newRgbColor.b);

    return 0;
}