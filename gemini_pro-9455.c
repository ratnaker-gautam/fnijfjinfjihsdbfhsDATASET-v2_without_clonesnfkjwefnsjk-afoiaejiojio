//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>

// Define the RGB color structure
typedef struct {
    int red;
    int green;
    int blue;
} rgb_color_t;

// Define the HSV color structure
typedef struct {
    float hue;
    float saturation;
    float value;
} hsv_color_t;

// Convert RGB to HSV
hsv_color_t rgb_to_hsv(rgb_color_t rgb) {
    hsv_color_t hsv;

    // Calculate the maximum and minimum RGB values
    float max = fmaxf(rgb.red, fmaxf(rgb.green, rgb.blue));
    float min = fminf(rgb.red, fminf(rgb.green, rgb.blue));

    // Calculate the hue
    if (max == min) {
        hsv.hue = 0;
    } else if (max == rgb.red) {
        hsv.hue = 60 * (rgb.green - rgb.blue) / (max - min) + 0;
    } else if (max == rgb.green) {
        hsv.hue = 60 * (rgb.blue - rgb.red) / (max - min) + 120;
    } else if (max == rgb.blue) {
        hsv.hue = 60 * (rgb.red - rgb.green) / (max - min) + 240;
    }

    // Calculate the saturation
    if (max == 0) {
        hsv.saturation = 0;
    } else {
        hsv.saturation = (max - min) / max;
    }

    // Calculate the value
    hsv.value = max;

    return hsv;
}

// Convert HSV to RGB
rgb_color_t hsv_to_rgb(hsv_color_t hsv) {
    rgb_color_t rgb;

    float h = hsv.hue / 60;
    float s = hsv.saturation;
    float v = hsv.value;

    int i = (int)h;
    float f = h - i;

    float p = v * (1 - s);
    float q = v * (1 - s * f);
    float t = v * (1 - s * (1 - f));

    switch (i) {
        case 0:
            rgb.red = v;
            rgb.green = t;
            rgb.blue = p;
            break;
        case 1:
            rgb.red = q;
            rgb.green = v;
            rgb.blue = p;
            break;
        case 2:
            rgb.red = p;
            rgb.green = v;
            rgb.blue = t;
            break;
        case 3:
            rgb.red = p;
            rgb.green = q;
            rgb.blue = v;
            break;
        case 4:
            rgb.red = t;
            rgb.green = p;
            rgb.blue = v;
            break;
        case 5:
            rgb.red = v;
            rgb.green = p;
            rgb.blue = q;
            break;
    }

    return rgb;
}

// Print the RGB color
void print_rgb(rgb_color_t rgb) {
    printf("(%d, %d, %d)\n", rgb.red, rgb.green, rgb.blue);
}

// Print the HSV color
void print_hsv(hsv_color_t hsv) {
    printf("(%f, %f, %f)\n", hsv.hue, hsv.saturation, hsv.value);
}

int main() {
    // Create an RGB color
    rgb_color_t rgb = {255, 0, 0};

    // Convert RGB to HSV
    hsv_color_t hsv = rgb_to_hsv(rgb);

    // Print the RGB color
    printf("RGB: ");
    print_rgb(rgb);

    // Print the HSV color
    printf("HSV: ");
    print_hsv(hsv);

    // Convert HSV to RGB
    rgb = hsv_to_rgb(hsv);

    // Print the RGB color
    printf("RGB: ");
    print_rgb(rgb);

    return 0;
}