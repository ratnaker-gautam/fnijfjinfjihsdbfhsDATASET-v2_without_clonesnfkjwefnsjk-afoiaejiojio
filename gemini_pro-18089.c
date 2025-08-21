//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This program converts a color code from one format to another.
// The supported formats are:
// - RGB (red, green, blue)
// - HSB (hue, saturation, brightness)
// - HEX (hexadecimal)

// Structure to store a color in RGB format.
typedef struct {
    int red;
    int green;
    int blue;
} rgb_color;

// Structure to store a color in HSB format.
typedef struct {
    int hue;
    int saturation;
    int brightness;
} hsb_color;

// Function to convert a color from RGB to HSB format.
void rgb_to_hsb(rgb_color rgb, hsb_color *hsb)
{
    int min, max, delta;

    // Calculate the minimum and maximum values of the RGB components.
    min = rgb.red;
    if (rgb.green < min) min = rgb.green;
    if (rgb.blue < min) min = rgb.blue;
    max = rgb.red;
    if (rgb.green > max) max = rgb.green;
    if (rgb.blue > max) max = rgb.blue;

    // Calculate the delta between the minimum and maximum values.
    delta = max - min;

    // Calculate the hue.
    if (delta == 0) {
        hsb->hue = 0;
    } else if (max == rgb.red) {
        hsb->hue = (60 * ((rgb.green - rgb.blue) / delta)) % 360;
    } else if (max == rgb.green) {
        hsb->hue = (60 * ((rgb.blue - rgb.red) / delta) + 120) % 360;
    } else {
        hsb->hue = (60 * ((rgb.red - rgb.green) / delta) + 240) % 360;
    }

    // Calculate the saturation.
    if (max == 0) {
        hsb->saturation = 0;
    } else {
        hsb->saturation = (100 * delta / max);
    }

    // Calculate the brightness.
    hsb->brightness = max;
}

// Function to convert a color from HSB to RGB format.
void hsb_to_rgb(hsb_color hsb, rgb_color *rgb)
{
    int hue, saturation, brightness;

    // Calculate the hue, saturation, and brightness.
    hue = hsb.hue;
    saturation = hsb.saturation;
    brightness = hsb.brightness;

    // Calculate the RGB components.
    if (saturation == 0) {
        rgb->red = rgb->green = rgb->blue = brightness;
    } else {
        int sector = hue / 60;
        int factor = hue % 60;
        int p = brightness * (100 - saturation) / 100;
        int q = brightness * (100 - (saturation * factor / 60)) / 100;
        int t = brightness * (100 - (saturation * (60 - factor) / 60)) / 100;

        switch (sector) {
            case 0:
                rgb->red = brightness;
                rgb->green = t;
                rgb->blue = p;
                break;
            case 1:
                rgb->red = q;
                rgb->green = brightness;
                rgb->blue = p;
                break;
            case 2:
                rgb->red = p;
                rgb->green = brightness;
                rgb->blue = t;
                break;
            case 3:
                rgb->red = p;
                rgb->green = q;
                rgb->blue = brightness;
                break;
            case 4:
                rgb->red = t;
                rgb->green = p;
                rgb->blue = brightness;
                break;
            case 5:
                rgb->red = brightness;
                rgb->green = p;
                rgb->blue = q;
                break;
        }
    }
}

// Function to convert a color from RGB to HEX format.
void rgb_to_hex(rgb_color rgb, char *hex)
{
    sprintf(hex, "#%02x%02x%02x", rgb.red, rgb.green, rgb.blue);
}

// Function to convert a color from HEX to RGB format.
void hex_to_rgb(char *hex, rgb_color *rgb)
{
    sscanf(hex, "#%02x%02x%02x", &rgb->red, &rgb->green, &rgb->blue);
}

// Function to print a color in RGB format.
void print_rgb(rgb_color rgb)
{
    printf("RGB (%d, %d, %d)\n", rgb.red, rgb.green, rgb.blue);
}

// Function to print a color in HSB format.
void print_hsb(hsb_color hsb)
{
    printf("HSB (%d, %d, %d)\n", hsb.hue, hsb.saturation, hsb.brightness);
}

// Function to print a color in HEX format.
void print_hex(char *hex)
{
    printf("HEX %s\n", hex);
}

// Main function.
int main(int argc, char *argv[])
{
    // Check if the user has specified a color code.
    if (argc < 2) {
        printf("Usage: %s <color code>\n", argv[0]);
        return 1;
    }

    // Get the color code from the user.
    char *color_code = argv[1];

    // Determine the format of the color code.
    int format;
    if (color_code[0] == '#') {
        format = 1;  // HEX
    } else if (color_code[0] == '(') {
        format = 2;  // RGB
    } else {
        format = 3;  // HSB
    }

    // Convert the color code to the other two formats.
    rgb_color rgb;
    hsb_color hsb;
    char hex[7];
    switch (format) {
        case 1:
            hex_to_rgb(color_code, &rgb);
            rgb_to_hsb(rgb, &hsb);
            rgb_to_hex(rgb, hex);
            break;
        case 2:
            sscanf(color_code, "(%d, %d, %d)", &rgb.red, &rgb.green, &rgb.blue);
            rgb_to_hsb(rgb, &hsb);
            rgb_to_hex(rgb, hex);
            break;
        case 3:
            sscanf(color_code, "(%d, %d, %d)", &hsb.hue, &hsb.saturation, &hsb.brightness);
            hsb_to_rgb(hsb, &rgb);
            rgb_to_hex(rgb, hex);
            break;
    }

    // Print the color code in all three formats.
    print_rgb(rgb);
    print_hsb(hsb);
    print_hex(hex);

    return 0;
}