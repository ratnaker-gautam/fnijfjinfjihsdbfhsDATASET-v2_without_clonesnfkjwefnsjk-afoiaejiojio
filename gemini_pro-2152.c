//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char r, g, b;
} RGB;

typedef struct {
    float h, s, v;
} HSV;

RGB hsv_to_rgb(HSV hsv) {
    RGB rgb;
    unsigned char region, remainder, p, q, t;

    if (hsv.s == 0) {
        rgb.r = rgb.g = rgb.b = hsv.v * 255;
    } else {
        region = hsv.h / 60;
        remainder = (unsigned char)(hsv.h - (region * 60));
        p = (unsigned char)(hsv.v * (1 - hsv.s));
        q = (unsigned char)(hsv.v * (1 - hsv.s * (remainder / 60)));
        t = (unsigned char)(hsv.v * (1 - hsv.s * (1 - (remainder / 60))));

        switch (region) {
            case 0:
                rgb.r = hsv.v * 255;
                rgb.g = t * 255;
                rgb.b = p * 255;
                break;
            case 1:
                rgb.r = q * 255;
                rgb.g = hsv.v * 255;
                rgb.b = p * 255;
                break;
            case 2:
                rgb.r = p * 255;
                rgb.g = hsv.v * 255;
                rgb.b = t * 255;
                break;
            case 3:
                rgb.r = p * 255;
                rgb.g = q * 255;
                rgb.b = hsv.v * 255;
                break;
            case 4:
                rgb.r = t * 255;
                rgb.g = p * 255;
                rgb.b = hsv.v * 255;
                break;
            case 5:
                rgb.r = hsv.v * 255;
                rgb.g = p * 255;
                rgb.b = q * 255;
                break;
        }
    }

    return rgb;
}

int main(void) {
    HSV hsv;
    RGB rgb;

    hsv.h = 120.0;
    hsv.s = 0.5;
    hsv.v = 1.0;

    rgb = hsv_to_rgb(hsv);

    printf("RGB: %d %d %d\n", rgb.r, rgb.g, rgb.b);

    return 0;
}