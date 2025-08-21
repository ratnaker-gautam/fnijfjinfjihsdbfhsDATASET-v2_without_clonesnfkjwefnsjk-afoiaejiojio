//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600

unsigned char pixels[WIDTH * HEIGHT * 3];

int main() {
    FILE *fp = fopen("output.ppm", "wb");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixels, sizeof(pixels), 1, fp);
    fclose(fp);

    return 0;
}

void draw_line(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx>dy ? dx : -dy)/2, e2;

    for (;;) {
        pixels[(y0 * WIDTH + x0) * 3] = 255;
        pixels[(y0 * WIDTH + x0) * 3 + 1] = 255;
        pixels[(y0 * WIDTH + x0) * 3 + 2] = 255;

        if (x0 == x1 && y0 == y1) break;
        e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 < dy) { err += dx; y0 += sy; }
    }
}

void draw_circle(int x0, int y0, int radius) {
    int x = radius, y = 0;
    int err = 0;

    while (x >= y) {
        pixels[(y0 + y) * WIDTH + (x0 + x)] = 255;
        pixels[(y0 + y) * WIDTH + (x0 - x)] = 255;
        pixels[(y0 - y) * WIDTH + (x0 + x)] = 255;
        pixels[(y0 - y) * WIDTH + (x0 - x)] = 255;
        pixels[(y0 + x) * WIDTH + (x0 + y)] = 255;
        pixels[(y0 + x) * WIDTH + (x0 - y)] = 255;
        pixels[(y0 - x) * WIDTH + (x0 + y)] = 255;
        pixels[(y0 - x) * WIDTH + (x0 - y)] = 255;

        if (err <= 0) {
            y++;
            err += 2*y + 1;
        }
        if (err > 0) {
            x--;
            err -= 2*x + 1;
        }
    }
}

void draw_rectangle(int x0, int y0, int width, int height) {
    for (int x = x0; x < x0 + width; x++) {
        pixels[(y0 * WIDTH + x) * 3] = 255;
        pixels[(y0 * WIDTH + x) * 3 + 1] = 255;
        pixels[(y0 * WIDTH + x) * 3 + 2] = 255;
    }
    for (int y = y0; y < y0 + height; y++) {
        pixels[(y * WIDTH + x0) * 3] = 255;
        pixels[(y * WIDTH + x0) * 3 + 1] = 255;
        pixels[(y * WIDTH + x0) * 3 + 2] = 255;
        pixels[(y * WIDTH + x0 + width - 1) * 3] = 255;
        pixels[(y * WIDTH + x0 + width - 1) * 3 + 1] = 255;
        pixels[(y * WIDTH + x0 + width - 1) * 3 + 2] = 255;
    }
}

void fill(int x, int y, unsigned char r, unsigned char g, unsigned char b) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    unsigned char *p = pixels + (y * WIDTH + x) * 3;
    if (p[0] == r && p[1] == g && p[2] == b) {
        return;
    }
    p[0] = r;
    p[1] = g;
    p[2] = b;
    fill(x + 1, y, r, g, b);
    fill(x - 1, y, r, g, b);
    fill(x, y + 1, r, g, b);
    fill(x, y - 1, r, g, b);
}