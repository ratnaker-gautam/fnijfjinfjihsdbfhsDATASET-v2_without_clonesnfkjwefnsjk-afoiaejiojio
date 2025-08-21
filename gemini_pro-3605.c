//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double red;
    double green;
    double blue;
} rgb;

typedef struct {
    double hue;
    double saturation;
    double value;
} hsv;

// Convert RGB to HSV
hsv rgb_to_hsv(rgb color) {
    hsv hsv;

    double min, max, delta;
    min = fmin(color.red, fmin(color.green, color.blue));
    max = fmax(color.red, fmax(color.green, color.blue));
    delta = max - min;

    hsv.value = max;

    if (delta == 0) {
        hsv.hue = 0;
        hsv.saturation = 0;
    } else {
        hsv.saturation = delta / max;

        if (color.red == max) {
            hsv.hue = (color.green - color.blue) / delta;
        } else if (color.green == max) {
            hsv.hue = 2 + (color.blue - color.red) / delta;
        } else {
            hsv.hue = 4 + (color.red - color.green) / delta;
        }

        hsv.hue *= 60;
        if (hsv.hue < 0) {
            hsv.hue += 360;
        }
    }

    return hsv;
}

// Convert HSV to RGB
rgb hsv_to_rgb(hsv color) {
    rgb rgb;

    double chroma = color.value * color.saturation;
    double hue_sector = color.hue / 60;
    double x = chroma * (1 - fabs(fmod(hue_sector, 2) - 1));

    double r, g, b;
    switch ((int) hue_sector) {
        case 0:
            r = chroma;
            g = x;
            b = 0;
            break;
        case 1:
            r = x;
            g = chroma;
            b = 0;
            break;
        case 2:
            r = 0;
            g = chroma;
            b = x;
            break;
        case 3:
            r = 0;
            g = x;
            b = chroma;
            break;
        case 4:
            r = x;
            g = 0;
            b = chroma;
            break;
        case 5:
            r = chroma;
            g = 0;
            b = x;
            break;
    }

    rgb.red = color.value - chroma + r;
    rgb.green = color.value - chroma + g;
    rgb.blue = color.value - chroma + b;

    return rgb;
}

// Print the color in various formats
void print_color(rgb color, hsv hsv) {
    printf("RGB: (%f, %f, %f)\n", color.red, color.green, color.blue);
    printf("HSV: (%f, %f, %f)\n", hsv.hue, hsv.saturation, hsv.value);
    printf("Hex: #%02x%02x%02x\n", (int) (color.red * 255), (int) (color.green * 255), (int) (color.blue * 255));
}

int main() {
    rgb color = { 0.5, 0.25, 0.75 };
    hsv hsv = rgb_to_hsv(color);
    print_color(color, hsv);

    hsv.hue += 30;
    color = hsv_to_rgb(hsv);
    print_color(color, hsv);

    return 0;
}