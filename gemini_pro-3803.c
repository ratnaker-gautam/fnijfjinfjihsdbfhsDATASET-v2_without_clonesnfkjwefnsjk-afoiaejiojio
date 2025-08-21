//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} RGB;

typedef struct {
    unsigned char hue;
    unsigned char saturation;
    unsigned char value;
} HSV;

RGB HSVtoRGB(HSV hsv) {
    unsigned char h = hsv.hue;
    unsigned char s = hsv.saturation;
    unsigned char v = hsv.value;

    unsigned char c = v * s / 255;
    unsigned char x = c * (1 - abs(((h / 60) % 2) - 1));
    unsigned char m = v - c;

    RGB rgb;
    switch (h / 60) {
        case 0:
            rgb.red = c;
            rgb.green = x;
            rgb.blue = 0;
            break;
        case 1:
            rgb.red = x;
            rgb.green = c;
            rgb.blue = 0;
            break;
        case 2:
            rgb.red = 0;
            rgb.green = c;
            rgb.blue = x;
            break;
        case 3:
            rgb.red = 0;
            rgb.green = x;
            rgb.blue = c;
            break;
        case 4:
            rgb.red = x;
            rgb.green = 0;
            rgb.blue = c;
            break;
        case 5:
            rgb.red = c;
            rgb.green = 0;
            rgb.blue = x;
            break;
    }

    rgb.red += m;
    rgb.green += m;
    rgb.blue += m;

    return rgb;
}

int main() {
    HSV hsv;
    hsv.hue = 120;
    hsv.saturation = 255;
    hsv.value = 255;

    RGB rgb = HSVtoRGB(hsv);

    printf("Red: %d\n", rgb.red);
    printf("Green: %d\n", rgb.green);
    printf("Blue: %d\n", rgb.blue);

    return 0;
}