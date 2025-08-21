//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

unsigned char pixels[WIDTH * HEIGHT * 3];

void draw_line(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx>dy ? dx : -dy)/2, e2;

    while (1) {
        pixels[(y0 * WIDTH + x0) * 3] = r;
        pixels[(y0 * WIDTH + x0) * 3 + 1] = g;
        pixels[(y0 * WIDTH + x0) * 3 + 2] = b;
        if (x0 == x1 && y0 == y1) break;
        e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 < dy) { err += dx; y0 += sy; }
    }
}

void draw_circle(int x0, int y0, int radius, unsigned char r, unsigned char g, unsigned char b) {
    int x = 0, y = radius;
    int dp = 1 - radius;

    do {
        draw_line(x0 - x, y0 - y, x0 + x, y0 - y, r, g, b);
        draw_line(x0 - x, y0 + y, x0 + x, y0 + y, r, g, b);
        draw_line(x0 - y, y0 - x, x0 + y, y0 - x, r, g, b);
        draw_line(x0 - y, y0 + x, x0 + y, y0 + x, r, g, b);
        if (dp < 0) dp += 2 * (++x) + 3;
        else dp += 2 * (++x) - 2 * (--y) + 5;
    } while (x < y);
}

void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    draw_line(x0, y0, x1, y1, r, g, b);
    draw_line(x1, y1, x2, y2, r, g, b);
    draw_line(x2, y2, x0, y0, r, g, b);
}

void draw_square(int x0, int y0, int side, unsigned char r, unsigned char g, unsigned char b) {
    draw_line(x0, y0, x0 + side, y0, r, g, b);
    draw_line(x0 + side, y0, x0 + side, y0 + side, r, g, b);
    draw_line(x0 + side, y0 + side, x0, y0 + side, r, g, b);
    draw_line(x0, y0 + side, x0, y0, r, g, b);
}

int main() {
    FILE *fp = fopen("image.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixels, 1, sizeof(pixels), fp);
    fclose(fp);

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int r = (i + j) % 256;
            int g = (i - j) % 256;
            int b = (i * j) % 256;
            pixels[(j * WIDTH + i) * 3] = r;
            pixels[(j * WIDTH + i) * 3 + 1] = g;
            pixels[(j * WIDTH + i) * 3 + 2] = b;
        }
    }

    draw_line(0, 0, WIDTH - 1, HEIGHT - 1, 255, 0, 0);
    draw_line(0, HEIGHT - 1, WIDTH - 1, 0, 0, 255, 0);
    draw_circle(WIDTH / 2, HEIGHT / 2, WIDTH / 4, 0, 255, 0);
    draw_triangle(WIDTH / 4, HEIGHT / 4, WIDTH / 2, HEIGHT / 2, WIDTH * 3 / 4, HEIGHT / 4, 255, 0, 255);
    draw_square(WIDTH / 4, HEIGHT * 3 / 4, WIDTH / 4, 0, 0, 255);

    return 0;
}