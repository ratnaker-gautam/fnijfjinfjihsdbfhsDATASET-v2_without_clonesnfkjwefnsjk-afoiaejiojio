//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdint-gcc.h>

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RGB;

void print_rgb(RGB color) {
    printf("RGB(%d, %d, %d)\n", color.r, color.g, color.b);
}

RGB hex_to_rgb(uint32_t hex) {
    return (RGB) {
        (hex >> 16) & 0xFF,
        (hex >> 8) & 0xFF,
        hex & 0xFF
    };
}

int main() {
    RGB red = { 255, 0, 0 };
    RGB green = { 0, 255, 0 };
    RGB blue = { 0, 0, 255 };
    RGB white = { 255, 255, 255 };
    RGB black = { 0, 0, 0 };

    print_rgb(red);
    print_rgb(green);
    print_rgb(blue);
    print_rgb(white);
    print_rgb(black);

    RGB purple = { 128, 0, 128 };
    RGB yellow = { 255, 255, 0 };
    RGB cyan = { 0, 255, 255 };

    print_rgb(purple);
    print_rgb(yellow);
    print_rgb(cyan);

    uint32_t hex_red = 0xFF0000;
    uint32_t hex_green = 0x00FF00;
    uint32_t hex_blue = 0x0000FF;

    RGB rgb_red = hex_to_rgb(hex_red);
    RGB rgb_green = hex_to_rgb(hex_green);
    RGB rgb_blue = hex_to_rgb(hex_blue);

    print_rgb(rgb_red);
    print_rgb(rgb_green);
    print_rgb(rgb_blue);

    return 0;
}