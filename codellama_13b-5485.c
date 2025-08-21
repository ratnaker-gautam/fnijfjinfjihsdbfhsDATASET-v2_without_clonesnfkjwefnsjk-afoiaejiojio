//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: relaxed
#include <stdio.h>

// Define a struct to store RGB values
typedef struct {
    int r;
    int g;
    int b;
} RGB;

// Define a struct to store HSV values
typedef struct {
    float h;
    float s;
    float v;
} HSV;

// Define a function to convert RGB to HSV
HSV rgb_to_hsv(RGB rgb) {
    float r = rgb.r / 255.0;
    float g = rgb.g / 255.0;
    float b = rgb.b / 255.0;

    float min = fminf(r, fminf(g, b));
    float max = fmaxf(r, fmaxf(g, b));
    float delta = max - min;

    float h = 0.0;
    float s = 0.0;
    float v = max;

    if (delta > 0.0) {
        if (max == r) {
            h = (g - b) / delta;
        } else if (max == g) {
            h = 2.0 + (b - r) / delta;
        } else {
            h = 4.0 + (r - g) / delta;
        }

        h *= 60.0;

        if (h < 0.0) {
            h += 360.0;
        }

        s = delta / v;
    }

    return (HSV){ h, s, v };
}

// Define a function to convert HSV to RGB
RGB hsv_to_rgb(HSV hsv) {
    float h = hsv.h / 60.0;
    float s = hsv.s;
    float v = hsv.v;

    float c = v * s;
    float x = c * (1.0 - fabs(fmod(h, 2.0) - 1.0));
    float m = v - c;

    float r = 0.0;
    float g = 0.0;
    float b = 0.0;

    if (h >= 0.0 && h < 1.0) {
        r = c;
        g = x;
        b = 0.0;
    } else if (h >= 1.0 && h < 2.0) {
        r = x;
        g = c;
        b = 0.0;
    } else if (h >= 2.0 && h < 3.0) {
        r = 0.0;
        g = c;
        b = x;
    } else if (h >= 3.0 && h < 4.0) {
        r = 0.0;
        g = x;
        b = c;
    } else if (h >= 4.0 && h < 5.0) {
        r = x;
        g = 0.0;
        b = c;
    } else {
        r = c;
        g = 0.0;
        b = x;
    }

    return (RGB){ (int)(255.0 * (r + m)), (int)(255.0 * (g + m)), (int)(255.0 * (b + m)) };
}

int main() {
    // Define an RGB color
    RGB rgb = { 100, 150, 200 };

    // Convert RGB to HSV
    HSV hsv = rgb_to_hsv(rgb);

    // Print HSV values
    printf("H: %f\n", hsv.h);
    printf("S: %f\n", hsv.s);
    printf("V: %f\n", hsv.v);

    // Convert HSV to RGB
    RGB new_rgb = hsv_to_rgb(hsv);

    // Print RGB values
    printf("R: %d\n", new_rgb.r);
    printf("G: %d\n", new_rgb.g);
    printf("B: %d\n", new_rgb.b);

    return 0;
}