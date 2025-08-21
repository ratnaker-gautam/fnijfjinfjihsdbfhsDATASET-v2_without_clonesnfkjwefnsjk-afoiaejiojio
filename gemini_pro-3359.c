//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the RGB color structure
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} rgb_color_t;

// Define the HSV color structure
typedef struct {
    float hue;
    float saturation;
    float value;
} hsv_color_t;

// Convert an RGB color to an HSV color
void rgb_to_hsv(rgb_color_t rgb, hsv_color_t *hsv) {
    float r = rgb.red / 255.0f;
    float g = rgb.green / 255.0f;
    float b = rgb.blue / 255.0f;

    float max = fmax(r, fmax(g, b));
    float min = fmin(r, fmin(g, b));
    float delta = max - min;

    // Calculate the hue
    if (delta == 0.0f) {
        hsv->hue = 0.0f;
    } else if (max == r) {
        hsv->hue = (g - b) / delta;
    } else if (max == g) {
        hsv->hue = 2.0f + (b - r) / delta;
    } else {
        hsv->hue = 4.0f + (r - g) / delta;
    }

    hsv->hue *= 60.0f;
    if (hsv->hue < 0.0f) {
        hsv->hue += 360.0f;
    }

    // Calculate the saturation
    if (max == 0.0f) {
        hsv->saturation = 0.0f;
    } else {
        hsv->saturation = delta / max;
    }

    // Calculate the value
    hsv->value = max;
}

// Convert an HSV color to an RGB color
void hsv_to_rgb(hsv_color_t hsv, rgb_color_t *rgb) {
    float h = hsv.hue / 60.0f;
    float s = hsv.saturation;
    float v = hsv.value;

    int i = (int)h;
    float f = h - i;

    float p = v * (1.0f - s);
    float q = v * (1.0f - s * f);
    float t = v * (1.0f - s * (1.0f - f));

    switch (i) {
        case 0:
            rgb->red = v * 255.0f;
            rgb->green = t * 255.0f;
            rgb->blue = p * 255.0f;
            break;
        case 1:
            rgb->red = q * 255.0f;
            rgb->green = v * 255.0f;
            rgb->blue = p * 255.0f;
            break;
        case 2:
            rgb->red = p * 255.0f;
            rgb->green = v * 255.0f;
            rgb->blue = t * 255.0f;
            break;
        case 3:
            rgb->red = p * 255.0f;
            rgb->green = q * 255.0f;
            rgb->blue = v * 255.0f;
            break;
        case 4:
            rgb->red = t * 255.0f;
            rgb->green = p * 255.0f;
            rgb->blue = v * 255.0f;
            break;
        case 5:
            rgb->red = v * 255.0f;
            rgb->green = p * 255.0f;
            rgb->blue = q * 255.0f;
            break;
    }
}

// Print the RGB and HSV values of a color
void print_color(rgb_color_t rgb, hsv_color_t hsv) {
    printf("RGB: (%u, %u, %u)\n", rgb.red, rgb.green, rgb.blue);
    printf("HSV: (%f, %f, %f)\n", hsv.hue, hsv.saturation, hsv.value);
}

int main() {
    // Create an RGB color
    rgb_color_t rgb = { 255, 128, 0 };

    // Convert the RGB color to an HSV color
    hsv_color_t hsv;
    rgb_to_hsv(rgb, &hsv);

    // Print the RGB and HSV values of the color
    print_color(rgb, hsv);

    // Change the hue of the HSV color
    hsv.hue += 30.0f;

    // Convert the HSV color back to an RGB color
    rgb_color_t new_rgb;
    hsv_to_rgb(hsv, &new_rgb);

    // Print the new RGB values of the color
    printf("New RGB: (%u, %u, %u)\n", new_rgb.red, new_rgb.green, new_rgb.blue);

    return 0;
}