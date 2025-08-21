//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int r; // Red component
    int g; // Green component
    int b; // Blue component
} RGB;

typedef struct {
    double h; // Hue component
    double s; // Saturation component
    double v; // Value component
} HSV;

void rgb_to_hsv(RGB rgb, HSV *hsv) {
    double r = rgb.r / 255.0;
    double g = rgb.g / 255.0;
    double b = rgb.b / 255.0;

    double cmax = r > g ? (r > b ? r : b) : (g > b ? g : b);
    double cmin = r < g ? (r < b ? r : b) : (g < b ? g : b);
    double delta = cmax - cmin;

    // calculate hue
    if (delta == 0) {
        hsv->h = 0; // undefined
    } else if (cmax == r) {
        hsv->h = 60 * fmod(((g - b) / delta), 6);
    } else if (cmax == g) {
        hsv->h = 60 * (((b - r) / delta) + 2);
    } else {
        hsv->h = 60 * (((r - g) / delta) + 4);
    }

    // calculate saturation
    hsv->s = (cmax == 0) ? 0 : (delta / cmax);

    // calculate value
    hsv->v = cmax;
}

void hsv_to_rgb(HSV hsv, RGB *rgb) {
    double r, g, b;
    double c = hsv.v * hsv.s;
    double x = c * (1 - fabs(fmod(hsv.h / 60.0, 2) - 1));
    double m = hsv.v - c;

    if (hsv.h < 60) {
        r = c; g = x; b = 0;
    } else if (hsv.h < 120) {
        r = x; g = c; b = 0;
    } else if (hsv.h < 180) {
        r = 0; g = c; b = x;
    } else if (hsv.h < 240) {
        r = 0; g = x; b = c;
    } else if (hsv.h < 300) {
        r = x; g = 0; b = c;
    } else {
        r = c; g = 0; b = x;
    }

    rgb->r = (r + m) * 255;
    rgb->g = (g + m) * 255;
    rgb->b = (b + m) * 255;
}

void print_rgb(RGB rgb) {
    printf("RGB: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
}

void print_hsv(HSV hsv) {
    printf("HSV: (%.2f, %.2f, %.2f)\n", hsv.h, hsv.s, hsv.v);
}

int main() {
    RGB rgb;
    HSV hsv;

    // Sample input
    printf("Enter RGB values (0-255) separated by spaces: ");
    if (scanf("%d %d %d", &rgb.r, &rgb.g, &rgb.b) != 3) {
        fprintf(stderr, "Error: Invalid input format.\n");
        return EXIT_FAILURE;
    }

    rgb_to_hsv(rgb, &hsv);
    printf("Converted RGB to HSV:\n");
    print_hsv(hsv);

    // Convert back to RGB and display
    hsv_to_rgb(hsv, &rgb);
    printf("Converted HSV back to RGB:\n");
    print_rgb(rgb);

    // Validate RGB limits
    if (rgb.r < 0 || rgb.r > 255 || rgb.g < 0 || rgb.g > 255 || rgb.b < 0 || rgb.b > 255) {
        fprintf(stderr, "Error: RGB values out of bounds.\n");
        return EXIT_FAILURE;
    }

    // End of program
    return EXIT_SUCCESS;
}