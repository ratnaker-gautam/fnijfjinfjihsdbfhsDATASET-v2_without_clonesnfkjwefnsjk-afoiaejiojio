//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int r;
    int g;
    int b;
} color_t;

color_t rgb_to_hsv(color_t rgb) {
    int max_rgb = 0;
    int min_rgb = 0;
    color_t hsv;

    if (rgb.r > max_rgb) {
        max_rgb = rgb.r;
    }
    if (rgb.g > max_rgb) {
        max_rgb = rgb.g;
    }
    if (rgb.b > max_rgb) {
        max_rgb = rgb.b;
    }

    if (rgb.r < min_rgb) {
        min_rgb = rgb.r;
    }
    if (rgb.g < min_rgb) {
        min_rgb = rgb.g;
    }
    if (rgb.b < min_rgb) {
        min_rgb = rgb.b;
    }

    if (max_rgb == min_rgb) {
        hsv.r = rgb.r;
        hsv.g = rgb.g;
        hsv.b = rgb.b;
    } else {
        float delta = max_rgb - min_rgb;
        float hue;

        if (rgb.r == max_rgb) {
            hue = 60 * ((rgb.g - rgb.b) / delta);
        } else if (rgb.g == max_rgb) {
            hue = 60 * ((rgb.b - rgb.r) / delta) + 120;
        } else {
            hue = 60 * ((rgb.r - rgb.g) / delta) + 240;
        }

        if (hue < 0) {
            hue += 360;
        } else if (hue > 360) {
            hue -= 360;
        }

        hsv.r = max_rgb;
        hsv.g = max_rgb;
        hsv.b = max_rgb;
    }

    return hsv;
}

int main() {
    color_t rgb = {255, 0, 0};
    color_t hsv = rgb_to_hsv(rgb);
    printf("RGB: (%d, %d, %d)\n", rgb.r, rgb.g, rgb.b);
    printf("HSV: (%d, %d, %d)\n", hsv.r, hsv.g, hsv.b);
    return 0;
}