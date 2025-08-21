//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: portable
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    // Define the RGB color code structure
    typedef struct {
        unsigned char red;
        unsigned char green;
        unsigned char blue;
    } rgb_t;

    // Define the HSV color code structure
    typedef struct {
        double hue;
        double saturation;
        double value;
    } hsv_t;

    // Define the color space conversion functions
    void rgb_to_hsv(rgb_t rgb, hsv_t *hsv);
    void hsv_to_rgb(hsv_t hsv, rgb_t *rgb);

    // Define the main function
    int main(int argc, char *argv[]) {
        // Check the number of arguments
        if (argc != 2) {
            printf("Usage: %s <color_code>\n", argv[0]);
            return 1;
        }

        // Get the color code from the argument
        char *color_code = argv[1];

        // Convert the color code to RGB
        rgb_t rgb;
        sscanf(color_code, "%hhu%hhu%hhu", &rgb.red, &rgb.green, &rgb.blue);

        // Convert the RGB to HSV
        hsv_t hsv;
        rgb_to_hsv(rgb, &hsv);

        // Print the HSV color code
        printf("HSV: %lf %lf %lf\n", hsv.hue, hsv.saturation, hsv.value);

        // Convert the HSV back to RGB
        rgb_t new_rgb;
        hsv_to_rgb(hsv, &new_rgb);

        // Print the RGB color code
        printf("RGB: %hhu%hhu%hhu\n", new_rgb.red, new_rgb.green, new_rgb.blue);

        return 0;
    }

    // Define the RGB to HSV conversion function
    void rgb_to_hsv(rgb_t rgb, hsv_t *hsv) {
        double r = rgb.red / 255.0;
        double g = rgb.green / 255.0;
        double b = rgb.blue / 255.0;

        double min = fmin(r, fmin(g, b));
        double max = fmax(r, fmax(g, b));
        double delta = max - min;

        hsv->value = max;
        hsv->saturation = delta / max;

        if (max == 0) {
            hsv->hue = 0;
        } else if (rgb.red == max) {
            hsv->hue = (g - b) / delta;
        } else if (rgb.green == max) {
            hsv->hue = 2 + (b - r) / delta;
        } else {
            hsv->hue = 4 + (r - g) / delta;
        }

        hsv->hue *= 60;
        if (hsv->hue < 0) {
            hsv->hue += 360;
        }
    }

    // Define the HSV to RGB conversion function
    void hsv_to_rgb(hsv_t hsv, rgb_t *rgb) {
        double h = hsv.hue / 60;
        double s = hsv.saturation;
        double v = hsv.value;

        double f = h - floor(h);

        double p = v * (1 - s);
        double q = v * (1 - s * f);
        double t = v * (1 - s * (1 - f));

        if (h < 1) {
            rgb->red = v * 255;
            rgb->green = t * 255;
            rgb->blue = p * 255;
        } else if (h < 2) {
            rgb->red = q * 255;
            rgb->green = v * 255;
            rgb->blue = p * 255;
        } else if (h < 3) {
            rgb->red = p * 255;
            rgb->green = v * 255;
            rgb->blue = t * 255;
        } else if (h < 4) {
            rgb->red = p * 255;
            rgb->green = q * 255;
            rgb->blue = v * 255;
        } else if (h < 5) {
            rgb->red = t * 255;
            rgb->green = p * 255;
            rgb->blue = v * 255;
        } else {
            rgb->red = v * 255;
            rgb->green = p * 255;
            rgb->blue = q * 255;
        }
    }