//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLOR 100

typedef struct {
    int r, g, b;
    char hex[7];
} Color;

void rgb2hex(Color *color) {
    int i;
    char hex_digits[17] = "0123456789ABCDEF";

    color->r = (color->r < 0) ? (color->r + 256) : color->r;
    color->g = (color->g < 0) ? (color->g + 256) : color->g;
    color->b = (color->b < 0) ? (color->b + 256) : color->b;

    color->hex[0] = '#';

    for (i = 0; i < 3; i++) {
        int value = color->r >> (i * 5);
        color->hex[i + 1] = hex_digits[value >> 4];
        color->hex[i + 2] = hex_digits[value & 0xF];

        if (i == 1 && color->g < 16) {
            strcat(color->hex, "0");
        }

        if (i == 2 && color->b < 16) {
            strcat(color->hex, "0");
        }

        color->r -= value * (1 << (i * 5));
    }
}

void print_color(Color color) {
    printf("%s\n", color.hex);
}

int main() {
    Color colors[MAX_COLOR];
    int i, j;

    for (i = 0; i < MAX_COLOR; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;

        rgb2hex(&colors[i]);

        for (j = 0; j < i; j++) {
            if (strcmp(colors[i].hex, colors[j].hex) == 0) {
                printf("Duplicate color found: %s\n", colors[i].hex);
                i--;
                break;
            }
        }
    }

    for (i = 0; i < MAX_COLOR; i++) {
        print_color(colors[i]);
    }

    return 0;
}