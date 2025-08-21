//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the supported color formats
typedef enum {
    RGB,
    HEX,
    HSL,
    CMYK
} ColorFormat;

// Define the RGB color structure
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} RGBColor;

// Define the HEX color structure
typedef struct {
    char hex[7];
} HEXColor;

// Define the HSL color structure
typedef struct {
    float hue;
    float saturation;
    float lightness;
} HSLColor;

// Define the CMYK color structure
typedef struct {
    float cyan;
    float magenta;
    float yellow;
    float black;
} CMYKColor;

// Define the color converter function
void convertColor(ColorFormat fromFormat, void *fromColor, ColorFormat toFormat, void *toColor) {
    // Convert from RGB to HEX
    if (fromFormat == RGB && toFormat == HEX) {
        RGBColor *rgb = (RGBColor *)fromColor;
        HEXColor *hex = (HEXColor *)toColor;
        sprintf(hex->hex, "#%02X%02X%02X", rgb->red, rgb->green, rgb->blue);
    }
    // Convert from HEX to RGB
    else if (fromFormat == HEX && toFormat == RGB) {
        HEXColor *hex = (HEXColor *)fromColor;
        RGBColor *rgb = (RGBColor *)toColor;
        sscanf(hex->hex, "#%02X%02X%02X", &rgb->red, &rgb->green, &rgb->blue);
    }
    // Convert from RGB to HSL
    else if (fromFormat == RGB && toFormat == HSL) {
        RGBColor *rgb = (RGBColor *)fromColor;
        HSLColor *hsl = (HSLColor *)toColor;
        float max = fmax(rgb->red, fmax(rgb->green, rgb->blue));
        float min = fmin(rgb->red, fmin(rgb->green, rgb->blue));
        hsl->lightness = (max + min) / 2;
        if (max == min) {
            hsl->hue = 0;
            hsl->saturation = 0;
        } else {
            float delta = max - min;
            if (hsl->lightness < 0.5) {
                hsl->saturation = delta / (max + min);
            } else {
                hsl->saturation = delta / (2 - max - min);
            }
            if (rgb->red == max) {
                hsl->hue = (rgb->green - rgb->blue) / delta;
            } else if (rgb->green == max) {
                hsl->hue = 2 + (rgb->blue - rgb->red) / delta;
            } else {
                hsl->hue = 4 + (rgb->red - rgb->green) / delta;
            }
            hsl->hue *= 60;
            if (hsl->hue < 0) {
                hsl->hue += 360;
            }
        }
    }
    // Convert from HSL to RGB
    else if (fromFormat == HSL && toFormat == RGB) {
        HSLColor *hsl = (HSLColor *)fromColor;
        RGBColor *rgb = (RGBColor *)toColor;
        float c = (1 - fabs(2 * hsl->lightness - 1)) * hsl->saturation;
        float x = c * (1 - fabs(fmod(hsl->hue / 60, 2) - 1));
        float m = hsl->lightness - c / 2;
        if (hsl->hue < 60) {
            rgb->red = c;
            rgb->green = x;
            rgb->blue = 0;
        } else if (hsl->hue < 120) {
            rgb->red = x;
            rgb->green = c;
            rgb->blue = 0;
        } else if (hsl->hue < 180) {
            rgb->red = 0;
            rgb->green = c;
            rgb->blue = x;
        } else if (hsl->hue < 240) {
            rgb->red = 0;
            rgb->green = x;
            rgb->blue = c;
        } else if (hsl->hue < 300) {
            rgb->red = x;
            rgb->green = 0;
            rgb->blue = c;
        } else {
            rgb->red = c;
            rgb->green = 0;
            rgb->blue = x;
        }
        rgb->red = (rgb->red + m) * 255;
        rgb->green = (rgb->green + m) * 255;
        rgb->blue = (rgb->blue + m) * 255;
    }
    // Convert from RGB to CMYK
    else if (fromFormat == RGB && toFormat == CMYK) {
        RGBColor *rgb = (RGBColor *)fromColor;
        CMYKColor *cmyk = (CMYKColor *)toColor;
        cmyk->cyan = 1 - rgb->red / 255.0;
        cmyk->magenta = 1 - rgb->green / 255.0;
        cmyk->yellow = 1 - rgb->blue / 255.0;
        cmyk->black = fmin(cmyk->cyan, fmin(cmyk->magenta, cmyk->yellow));
    }
    // Convert from CMYK to RGB
    else if (fromFormat == CMYK && toFormat == RGB) {
        CMYKColor *cmyk = (CMYKColor *)fromColor;
        RGBColor *rgb = (RGBColor *)toColor;
        rgb->red = (1 - cmyk->cyan) * (1 - cmyk->black) * 255;
        rgb->green = (1 - cmyk->magenta) * (1 - cmyk->black) * 255;
        rgb->blue = (1 - cmyk->yellow) * (1 - cmyk->black) * 255;
    }
}

// Print the color in the specified format
void printColor(ColorFormat format, void *color) {
    switch (format) {
        case RGB:
            RGBColor *rgb = (RGBColor *)color;
            printf("RGB (%d, %d, %d)\n", rgb->red, rgb->green, rgb->blue);
            break;
        case HEX:
            HEXColor *hex = (HEXColor *)color;
            printf("HEX (%s)\n", hex->hex);
            break;
        case HSL:
            HSLColor *hsl = (HSLColor *)color;
            printf("HSL (%.2f, %.2f, %.2f)\n", hsl->hue, hsl->saturation, hsl->lightness);
            break;
        case CMYK:
            CMYKColor *cmyk = (CMYKColor *)color;
            printf("CMYK (%.2f, %.2f, %.2f, %.2f)\n", cmyk->cyan, cmyk->magenta, cmyk->yellow, cmyk->black);
            break;
    }
}

// Main function
int main() {
    // Define the input and output colors
    RGBColor rgb = {255, 0, 0};
    HEXColor hex;
    HSLColor hsl;
    CMYKColor cmyk;

    // Convert the input color to different formats
    convertColor(RGB, &rgb, HEX, &hex);
    convertColor(RGB, &rgb, HSL, &hsl);
    convertColor(RGB, &rgb, CMYK, &cmyk);

    // Print the converted colors
    printf("Input Color:\n");
    printColor(RGB, &rgb);
    printf("Converted Colors:\n");
    printColor(HEX, &hex);
    printColor(HSL, &hsl);
    printColor(CMYK, &cmyk);

    return 0;
}