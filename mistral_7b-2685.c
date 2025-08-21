//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 10

typedef struct {
    unsigned char r, g, b;
} pixel_t;

void write_ascii_char(int x, int y, char symbol, pixel_t color) {
    int i;

    for (i = 0; i < 3; i++) {
        int row = y + i;
        int line_offset = row * WIDTH + x;

        if (i == 0) {
            putchar(symbol);
            continue;
        }

        if (color.r > 0) {
            putchar('#');
            if (color.r < 50)
                putchar('0');
            color.r -= 50;
        } else {
            putchar(' ');
        }

        if (color.g > 0) {
            putchar(':');
            if (color.g < 50)
                putchar('0');
            color.g -= 50;
        } else {
            putchar(' ');
        }

        if (color.b > 0) {
            putchar('.');
            if (color.b < 50)
                putchar('0');
            color.b -= 50;
        } else {
            putchar(' ');
        }
    }
}

void draw_rectangle(int x, int y, int width, int height, pixel_t color) {
    int i, j;

    for (i = y; i < y + height; i++) {
        for (j = x; j < x + width; j++) {
            write_ascii_char(j, i, '*', color);
        }
    }
}

int main() {
    pixel_t red = {255, 0, 0};

    draw_rectangle(0, 0, WIDTH, HEIGHT, red);

    return 0;
}