//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_LENGTH 7

void rgb_from_hex(unsigned int hex_color, unsigned char *rgb) {
    unsigned char r, g, b;
    hex_color = hex_color & 0x00FFFFFF;

    r = (hex_color >> 16) & 0xFF;
    g = (hex_color >> 8) & 0xFF;
    b = hex_color & 0xFF;

    rgb[0] = r;
    rgb[1] = g;
    rgb[2] = b;
}

void print_color_in_romeo_and_juliet_style(unsigned int hex_color) {
    unsigned char rgb[3];
    rgb_from_hex(hex_color, rgb);

    printf("\nOnce upon a time,\n");
    printf("In fair Verona,\n");
    printf("Where we lay our scene,\n");
    printf("Two star-cross'd lovers take their life;\n");
    printf("The bright and fiery Romeo,\n");
    printf("Of house Montague,\n");
    printf("His love being Juliet Capulet,\n");
    printf("Of house Capulet.\n");
    printf("The color of their passion,\n");
    printf("In RGB, we shall display,\n");
    printf("Red: %d,\n", rgb[0]);
    printf("Green: %d,\n", rgb[1]);
    printf("Blue: %d.\n", rgb[2]);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <HEX color code>\n", argv[0]);
        return 1;
    }

    unsigned int hex_color = strtoul(argv[1], NULL, 16);

    print_color_in_romeo_and_juliet_style(hex_color);

    return 0;
}