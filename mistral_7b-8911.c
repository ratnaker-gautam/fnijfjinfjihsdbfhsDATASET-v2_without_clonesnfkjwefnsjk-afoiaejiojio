//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define RED(x) ((x & 0xFF0000) >> 16)
#define GREEN(x) ((x & 0x00FF00) >> 8)
#define BLUE(x) (x & 0x0000FF)
#define HEX_TO_RGB(c) (0x##c ##c << 12 | 0x##c ##c << 8 | 0x##c ##c)

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} ColorRGB;

typedef struct {
    char hex[3];
    unsigned char r;
    unsigned char g;
    unsigned char b;
} ColorHEX;

void rgb_to_hex(ColorRGB color, ColorHEX* hex_color) {
    sprintf(hex_color->hex, "%02X%02X%02X", color.r, color.g, color.b);
    hex_color->r = color.r;
    hex_color->g = color.g;
    hex_color->b = color.b;
}

void hex_to_rgb(ColorHEX hex_color, ColorRGB* color) {
    sscanf(hex_color.hex, "%2hhX%2hhX%2hhX", &color->r, &color->g, &color->b);
}

void print_color(ColorHEX hex_color) {
    printf("%s (%d, %d, %d)\n", hex_color.hex, hex_color.r, hex_color.g, hex_color.b);
}

void print_color_rgb(ColorRGB color) {
    printf("(R: %d, G: %d, B: %d)", color.r, color.g, color.b);
}

int main() {
    ColorRGB color_rgb = { 255, 0, 0 };
    ColorHEX color_hex;

    printf("RGB: ");
    print_color_rgb(color_rgb);
    printf("\n");

    rgb_to_hex(color_rgb, &color_hex);
    printf("HEX: ");
    print_color(color_hex);

    ColorRGB color_rgb_from_hex;
    hex_to_rgb(color_hex, &color_rgb_from_hex);
    printf("RGB (from HEX): ");
    print_color_rgb(color_rgb_from_hex);

    return 0;
}