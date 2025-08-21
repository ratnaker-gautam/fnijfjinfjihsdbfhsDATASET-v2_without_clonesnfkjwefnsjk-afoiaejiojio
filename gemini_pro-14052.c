//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

unsigned char pixel_data[WIDTH * HEIGHT * 3];

void put_pixel(int x, int y, unsigned char r, unsigned char g, unsigned char b) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    pixel_data[(y * WIDTH + x) * 3 + 0] = r;
    pixel_data[(y * WIDTH + x) * 3 + 1] = g;
    pixel_data[(y * WIDTH + x) * 3 + 2] = b;
}

void draw_line(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2;
    while (1) {
        put_pixel(x0, y0, r, g, b);
        if (x0 == x1 && y0 == y1) {
            break;
        }
        int e2 = err;
        if (e2 > -dx) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dy) {
            err += dx;
            y0 += sy;
        }
    }
}

void draw_circle(int x0, int y0, int radius, unsigned char r, unsigned char g, unsigned char b) {
    int x = 0, y = radius;
    int d = 3 - 2 * radius;
    while (y >= x) {
        put_pixel(x0 + x, y0 + y, r, g, b);
        put_pixel(x0 + y, y0 + x, r, g, b);
        put_pixel(x0 - x, y0 + y, r, g, b);
        put_pixel(x0 - y, y0 + x, r, g, b);
        put_pixel(x0 + x, y0 - y, r, g, b);
        put_pixel(x0 + y, y0 - x, r, g, b);
        put_pixel(x0 - x, y0 - y, r, g, b);
        put_pixel(x0 - y, y0 - x, r, g, b);
        if (d < 0) {
            d += 4 * x + 6;
        } else {
            d += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

int main() {
    int i, j;
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        pixel_data[i * 3 + 0] = 0;
        pixel_data[i * 3 + 1] = 0;
        pixel_data[i * 3 + 2] = 0;
    }

    draw_line(0, 0, WIDTH - 1, HEIGHT - 1, 255, 0, 0);
    draw_line(WIDTH - 1, 0, 0, HEIGHT - 1, 0, 255, 0);
    draw_circle(WIDTH / 2, HEIGHT / 2, 100, 0, 0, 255);

    FILE *fp = fopen("pixel_art.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixel_data, WIDTH * HEIGHT * 3, 1, fp);
    fclose(fp);

    return 0;
}