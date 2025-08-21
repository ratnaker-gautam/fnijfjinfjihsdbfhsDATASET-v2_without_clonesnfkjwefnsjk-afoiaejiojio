//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    float h;
    float s;
    float v;
} HSV;

void rgbToHSV(float r, float g, float b, HSV *hsv) {
    float min, max, delta;

    min = (r < g) ? (r) : g;
    min = (min < b) ? min : b;

    max = (r > g) ? r : g;
    max = (max > b) ? max : b;

    hsv->v = max;

    delta = max - min;
    if (delta < 0.0001f) {
        hsv->s = 0.0f;
        hsv->h = 0.0f;
        return;
    }

    if (max > 0.0f) {
        hsv->s = (delta / max);
    } else {
        hsv->s = 1.0f;
        hsv->h = NAN;
        return;
    }

    if (r == max) {
        hsv->h = (g - b) / delta;
    } else if (g == max) {
        hsv->h = 2.0f + (b - r) / delta;
    } else {
        hsv->h = 4.0f + (r - g) / delta;
    }

    hsv->h *= 60.0f;

    if (hsv->h < 0.0f) {
        hsv->h += 360.0f;
    }
}

void printHSV(HSV hsv) {
    printf("HSV: H = %0.2f, S = %0.2f, V = %0.2f\n", hsv.h, hsv.s, hsv.v);
}

int main() {
    float r = 255.0f;
    float g = 0.0f;
    float b = 0.0f;

    HSV hsv;

    rgbToHSV(r, g, b, &hsv);
    printHSV(hsv);

    return 0;
}