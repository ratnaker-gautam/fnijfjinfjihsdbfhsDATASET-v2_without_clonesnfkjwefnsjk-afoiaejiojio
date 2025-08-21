//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char r;
    char g;
    char b;
} RGB;

RGB hexToRGB(char* hex) {
    RGB rgb;
    int r, g, b;

    if (sscanf(hex, "#%02x%02x%02x", &r, &g, &b) != 3) {
        printf("Invalid hex color code: %s\n", hex);
        exit(EXIT_FAILURE);
    }

    rgb.r = r;
    rgb.g = g;
    rgb.b = b;

    return rgb;
}

void rgbToCmyk(RGB rgb, RGB* cmyk) {
    float k;
    float r = rgb.r / 255.0;
    float g = rgb.g / 255.0;
    float b = rgb.b / 255.0;

    k = 1.0 - fmax(fmax(r, g), b);

    cmyk->r = (r / k) * (1 - k) < 0.0031308 ? (0.0126 * (r / k) + 0.05) : (0.05 * log2(r / k + 0.05));
    cmyk->g = (g / k) * (1 - k) < 0.0031308 ? (0.0126 * (g / k) + 0.05) : (0.05 * log2(g / k + 0.05));
    cmyk->b = (b / k) * (1 - k) < 0.0031308 ? (0.0126 * (b / k) + 0.05) : (0.05 * log2(b / k + 0.05));

    cmyk->r *= 100;
    cmyk->g *= 100;
    cmyk->b *= 100;

    if (cmyk->r < 0) cmyk->r *= -1;
    if (cmyk->g < 0) cmyk->g *= -1;
    if (cmyk->b < 0) cmyk->b *= -1;

    cmyk->r = round(cmyk->r);
    cmyk->g = round(cmyk->g);
    cmyk->b = round(cmyk->b);
}

void printCmyk(RGB cmyk) {
    printf("C: %d, M: %d, Y: %d, K: %d\n", cmyk.r, cmyk.g, cmyk.b, cmyk.r + cmyk.g + cmyk.b);
}

int main() {
    char hexColor[8];
    RGB rgb, cmyk;

    printf("Enter a hex color code (#RGB or #RRGGBB): ");
    scanf("%s", hexColor);

    rgb = hexToRGB(hexColor);

    rgbToCmyk(rgb, &cmyk);

    printCmyk(cmyk);

    return EXIT_SUCCESS;
}