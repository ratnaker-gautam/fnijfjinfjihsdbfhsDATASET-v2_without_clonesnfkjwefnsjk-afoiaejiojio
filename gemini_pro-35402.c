//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

unsigned char pixels[WIDTH * HEIGHT];

void init_pixels() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i] = 0;
    }
}

void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x2 - x1) > 0 ? 1 : -1;
    int sy = (y2 - y1) > 0 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2;
    int x = x1, y = y1;

    while (1) {
        pixels[y * WIDTH + x] = 255;
        if (x == x2 && y == y2) break;
        int e2 = err;
        if (e2 > -dx) { err -= dy; x += sx; }
        if (e2 < dy) { err += dx; y += sy; }
    }
}

void draw_circle(int x0, int y0, int radius) {
    int x = 0, y = radius;
    int dp = 1 - radius;

    while (y >= 0) {
        pixels[(y0 + y) * WIDTH + (x0 + x)] = 255;
        pixels[(y0 + y) * WIDTH + (x0 - x)] = 255;
        pixels[(y0 - y) * WIDTH + (x0 + x)] = 255;
        pixels[(y0 - y) * WIDTH + (x0 - x)] = 255;

        if (dp < 0) {
            dp += 2 * x + 3;
        } else {
            dp += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

void draw_spiral(int x0, int y0, int radius) {
    int x = 0, y = 0;
    int dx = 0, dy = -1;
    int err = radius;

    while (x < radius) {
        pixels[(y0 + y) * WIDTH + (x0 + x)] = 255;

        if (err > dx) {
            dy++;
            err -= dx;
            dx++;
        } else {
            dx++;
            err += dy;
            dy--;
        }
        x = x0 + dx;
        y = y0 + dy;
    }
}

void draw_bezier_curve(int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3) {
    float t, t2, t3;
    int x, y;

    for (float i = 0.0; i <= 1.0; i += 0.01) {
        t = 1.0 - i;
        t2 = t * t;
        t3 = t2 * t;

        x = round(t3 * x0 + 3.0 * t2 * t * x1 + 3.0 * t * t2 * x2 + t3 * x3);
        y = round(t3 * y0 + 3.0 * t2 * t * y1 + 3.0 * t * t2 * y2 + t3 * y3);

        pixels[y * WIDTH + x] = 255;
    }
}

void save_pixels_to_ppm(char *filename) {
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixels, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main(int argc, char *argv[]) {
    init_pixels();

    draw_line(20, 20, 80, 80);
    draw_circle(50, 50, 20);
    draw_spiral(10, 90, 20);
    draw_bezier_curve(10, 10, 20, 90, 80, 10, 90, 90);

    save_pixels_to_ppm("pixels.ppm");

    return 0;
}