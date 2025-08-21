//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    float r;
    float g;
    float b;
} RGB;

typedef struct {
    float c;
    float m;
    float y;
    float k;
} CMYK;

void rgbToCmyk(RGB rgb, CMYK *cmyk) {
    float r = rgb.r / 255.0;
    float g = rgb.g / 255.0;
    float b = rgb.b / 255.0;

    float max = fmax(fmax(r, g), b);
    float min = fmin(fmin(r, g), b);

    cmyk->c = (r > max) ? (1.0 - r / max) : 0.0;
    cmyk->m = (g > max) ? (1.0 - g / max) : (r > max) ? cmyk->c : 0.0;
    cmyk->y = (max + min) > 0.03928 ? (1.0 - ((max + min) / (2.4 * 0.3 * 255.0))) : (max + min) / 255.0;
    cmyk->k = 1.0 - fmax(cmyk->c, fmax(cmyk->m, cmyk->y));
}

int main() {
    RGB rgb = {255, 128, 0}; // Orange color
    CMYK cmyk;

    printf("RGB: (%d, %d, %d)\n", (int) rgb.r * 255, (int) rgb.g * 255, (int) rgb.b * 255);

    rgbToCmyk(rgb, &cmyk);

    printf("CMYK: (%.2f, %.2f, %.2f, %.2f)\n", cmyk.c, cmyk.m, cmyk.y, cmyk.k);

    printf("\nHappy Colors!\n");
    printf("Your orange color in CMYK is:\n");
    printf("C: %.2f\n", cmyk.c);
    printf("M: %.2f\n", cmyk.m);
    printf("Y: %.2f\n", cmyk.y);
    printf("K: %.2f\n", cmyk.k);

    return 0;
}