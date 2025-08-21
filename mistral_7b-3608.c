//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 64
#define HEIGHT 64

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} pixel;

pixel palette[16] = {
    {255, 0, 0}, {0, 255, 0}, {0, 0, 255},
    {255, 255, 0}, {0, 255, 255}, {255, 0, 255},
    {128, 128, 128}, {255, 128, 128},
    {0, 255, 255}, {255, 128, 128}, {128, 128, 128},
    {128, 0, 128}, {128, 128, 0}, {128, 0, 0}
};

pixel image[WIDTH][HEIGHT];

void putpixel(int x, int y, pixel color) {
    image[x][y] = color;
}

void line(int x1, int y1, int x2, int y2, pixel color) {
    int dx, dy, steps;
    if (x2 < x1) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
        int temp2 = y1;
        y1 = y2;
        y2 = temp2;
    }
    dx = x2 - x1;
    dy = abs(y2 - y1);

    putpixel(x1, y1, color);
    steps = 2;
    if (dy > dx) {
        steps = dy / dx;
    }

    x1++;
    y1++;

    for (; x1 <= x2; x1++) {
        putpixel(x1, y1, color);
        if (y1 != y2) {
            y1 += steps;
        }
    }
}

int main() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            putpixel(i, j, palette[i % 16]);
        }
    }

    line(0, 10, 50, 20, palette[5]);
    line(50, 20, 63, 30, palette[13]);

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            putchar(image[i][j].b < 16 ? image[i][j].b * 3 + 48 : image[i][j].b > 15 ? image[i][j].b * 3 + 51 : image[i][j].b);
        }
        putchar('\n');
    }

    return 0;
}