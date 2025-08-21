//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

unsigned char pixels[WIDTH * HEIGHT * 3];

void draw_line(int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx - dy;

    while (true) {
        pixels[(y1 * WIDTH + x1) * 3 + 0] = r;
        pixels[(y1 * WIDTH + x1) * 3 + 1] = g;
        pixels[(y1 * WIDTH + x1) * 3 + 2] = b;

        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;

        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }

        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_circle(int x, int y, int r, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2) {
    int x1 = x - r;
    int y1 = y - r;
    int x2 = x + r;
    int y2 = y + r;

    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            int dx = i - x;
            int dy = j - y;
            int d = sqrt(dx * dx + dy * dy);

            if (d < r) {
                float t = d / r;
                unsigned char r = (1 - t) * r1 + t * r2;
                unsigned char g = (1 - t) * g1 + t * g2;
                unsigned char b = (1 - t) * b1 + t * b2;

                pixels[(j * WIDTH + i) * 3 + 0] = r;
                pixels[(j * WIDTH + i) * 3 + 1] = g;
                pixels[(j * WIDTH + i) * 3 + 2] = b;
            }
        }
    }
}

void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3, unsigned char r, unsigned char g, unsigned char b) {
    draw_line(x1, y1, x2, y2, r, g, b);
    draw_line(x2, y2, x3, y3, r, g, b);
    draw_line(x3, y3, x1, y1, r, g, b);
}

void draw_square(int x, int y, int size, unsigned char r, unsigned char g, unsigned char b) {
    draw_line(x, y, x + size, y, r, g, b);
    draw_line(x + size, y, x + size, y + size, r, g, b);
    draw_line(x + size, y + size, x, y + size, r, g, b);
    draw_line(x, y + size, x, y, r, g, b);
}

void draw_image(const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (f == NULL) {
        perror("Error opening file");
        return;
    }

    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixels, WIDTH * HEIGHT * 3, 1, f);
    fclose(f);
}

int main() {
    // Draw a blue background
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i * 3 + 0] = 0;
        pixels[i * 3 + 1] = 0;
        pixels[i * 3 + 2] = 255;
    }

    // Draw a red circle
    draw_circle(WIDTH / 2, HEIGHT / 2, 100, 255, 0, 0, 255, 0, 0);

    // Draw a green square
    draw_square(100, 100, 100, 0, 255, 0);

    // Draw a yellow triangle
    draw_triangle(200, 200, 300, 200, 250, 300, 255, 255, 0);

    // Save the image to a file
    draw_image("image.ppm");

    return 0;
}