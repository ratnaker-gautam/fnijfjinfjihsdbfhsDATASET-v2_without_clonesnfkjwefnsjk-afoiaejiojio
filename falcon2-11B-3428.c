//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: surprised
#include <stdio.h>

typedef struct {
    int r, g, b;
} RGBColor;

typedef struct {
    int h, s, l;
} HSLColor;

void rgb_to_hsl(RGBColor r, HSLColor hsl) {
    float r_f = r.r / 255.0;
    float g_f = r.g / 255.0;
    float b_f = r.b / 255.0;

    float max = fmaxf(fmaxf(r_f, g_f), b_f);
    float min = fminf(fminf(r_f, g_f), b_f);
    float delta = max - min;

    float l_f = (max + min) / 2;

    float s_f = delta / (max + min + 0.00001f);

    if (delta == 0) {
        hsl.h = 0;
    } else {
        if (max == r_f) {
            hsl.h = (g_f - b_f) / delta;
        } else if (max == g_f) {
            hsl.h = (b_f - r_f) / delta + 2;
        } else {
            hsl.h = (r_f - g_f) / delta + 4;
        }
    }

    if (hsl.h < 0) {
        hsl.h += 1;
    }

    hsl.s = s_f;
    hsl.l = l_f;
}

int main() {
    RGBColor r = {255, 0, 0};
    HSLColor hsl = {0, 0, 0};

    rgb_to_hsl(r, hsl);

    printf("RGB: %d, %d, %d\n", r.r, r.g, r.b);
    printf("HSL: %d, %d, %d\n", hsl.h, hsl.s, hsl.l);

    return 0;
}