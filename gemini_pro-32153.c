//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} RGB;

typedef struct {
    float h;
    float s;
    float v;
} HSV;

// Convert RGB to HSV
HSV rgb_to_hsv(RGB rgb) {
    HSV hsv;

    // Calculate the maximum and minimum values of the RGB components
    unsigned char max = fmax(rgb.r, fmax(rgb.g, rgb.b));
    unsigned char min = fmin(rgb.r, fmin(rgb.g, rgb.b));

    // Calculate the hue
    if (max == rgb.r) {
        hsv.h = (60 * (rgb.g - rgb.b) / (max - min)) + 360;
    } else if (max == rgb.g) {
        hsv.h = (60 * (rgb.b - rgb.r) / (max - min)) + 120;
    } else {
        hsv.h = (60 * (rgb.r - rgb.g) / (max - min)) + 240;
    }

    // Calculate the saturation
    if (max == 0) {
        hsv.s = 0;
    } else {
        hsv.s = 1 - (min / max);
    }

    // Calculate the value
    hsv.v = max / 255.0;

    return hsv;
}

// Convert HSV to RGB
RGB hsv_to_rgb(HSV hsv) {
    RGB rgb;

    float c = hsv.s * hsv.v;
    float x = c * (1 - fabs(fmod(hsv.h / 60.0, 2) - 1));
    float m = hsv.v - c;

    if (hsv.h < 60) {
        rgb.r = (c + m) * 255;
        rgb.g = (x + m) * 255;
        rgb.b = m * 255;
    } else if (hsv.h < 120) {
        rgb.r = (x + m) * 255;
        rgb.g = (c + m) * 255;
        rgb.b = m * 255;
    } else if (hsv.h < 180) {
        rgb.r = m * 255;
        rgb.g = (c + m) * 255;
        rgb.b = (x + m) * 255;
    } else if (hsv.h < 240) {
        rgb.r = m * 255;
        rgb.g = (x + m) * 255;
        rgb.b = (c + m) * 255;
    } else if (hsv.h < 300) {
        rgb.r = (x + m) * 255;
        rgb.g = m * 255;
        rgb.b = (c + m) * 255;
    } else {
        rgb.r = (c + m) * 255;
        rgb.g = m * 255;
        rgb.b = (x + m) * 255;
    }

    return rgb;
}

// Print the RGB and HSV values of a color
void print_color(RGB rgb, HSV hsv) {
    printf("RGB: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
    printf("HSV: (%.2f, %.2f, %.2f)\n", hsv.h, hsv.s, hsv.v);
}

int main() {
    // Define some RGB colors
    RGB red = {255, 0, 0};
    RGB green = {0, 255, 0};
    RGB blue = {0, 0, 255};
    RGB yellow = {255, 255, 0};
    RGB magenta = {255, 0, 255};
    RGB cyan = {0, 255, 255};

    // Convert the RGB colors to HSV
    HSV red_hsv = rgb_to_hsv(red);
    HSV green_hsv = rgb_to_hsv(green);
    HSV blue_hsv = rgb_to_hsv(blue);
    HSV yellow_hsv = rgb_to_hsv(yellow);
    HSV magenta_hsv = rgb_to_hsv(magenta);
    HSV cyan_hsv = rgb_to_hsv(cyan);

    // Print the RGB and HSV values of the colors
    print_color(red, red_hsv);
    print_color(green, green_hsv);
    print_color(blue, blue_hsv);
    print_color(yellow, yellow_hsv);
    print_color(magenta, magenta_hsv);
    print_color(cyan, cyan_hsv);

    return 0;
}