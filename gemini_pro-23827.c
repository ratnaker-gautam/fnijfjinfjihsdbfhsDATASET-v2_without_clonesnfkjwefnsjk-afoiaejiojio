//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: shocked
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

unsigned char pixels[WIDTH * HEIGHT * 4];

void drawLine(int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    int dx, dy, steps, i;
    float xIncrement, yIncrement, x, y;

    dx = x2 - x1;
    dy = y2 - y1;

    if (abs(dx) > abs(dy)) {
        steps = abs(dx);
    } else {
        steps = abs(dy);
    }

    xIncrement = dx / (float)steps;
    yIncrement = dy / (float)steps;

    x = x1;
    y = y1;

    for (i = 0; i < steps; i++) {
        pixels[(int)round(y) * WIDTH + (int)round(x)] = r;
        pixels[(int)round(y) * WIDTH + (int)round(x) + 1] = g;
        pixels[(int)round(y) * WIDTH + (int)round(x) + 2] = b;

        x += xIncrement;
        y += yIncrement;
    }
}

void drawCircle(int x, int y, int radius, unsigned char r, unsigned char g, unsigned char b) {
    int f = 1 - radius;
    int ddF_x = 1;
    int ddF_y = -2 * radius;
    int x1 = 0;
    int y1 = radius;

    pixels[(y + radius) * WIDTH + (x + radius)] = r;
    pixels[(y + radius) * WIDTH + (x + radius) + 1] = g;
    pixels[(y + radius) * WIDTH + (x + radius) + 2] = b;
    pixels[(y + radius) * WIDTH + (x - radius)] = r;
    pixels[(y + radius) * WIDTH + (x - radius) + 1] = g;
    pixels[(y + radius) * WIDTH + (x - radius) + 2] = b;
    pixels[(y - radius) * WIDTH + (x + radius)] = r;
    pixels[(y - radius) * WIDTH + (x + radius) + 1] = g;
    pixels[(y - radius) * WIDTH + (x + radius) + 2] = b;
    pixels[(y - radius) * WIDTH + (x - radius)] = r;
    pixels[(y - radius) * WIDTH + (x - radius) + 1] = g;
    pixels[(y - radius) * WIDTH + (x - radius) + 2] = b;

    while (x1 < y1) {
        if (f >= 0) {
            y1--;
            ddF_y += 2;
            f += ddF_y;
        }
        x1++;
        ddF_x += 2;
        f += ddF_x;

        pixels[(y + y1) * WIDTH + (x + x1)] = r;
        pixels[(y + y1) * WIDTH + (x + x1) + 1] = g;
        pixels[(y + y1) * WIDTH + (x + x1) + 2] = b;
        pixels[(y - y1) * WIDTH + (x + x1)] = r;
        pixels[(y - y1) * WIDTH + (x + x1) + 1] = g;
        pixels[(y - y1) * WIDTH + (x + x1) + 2] = b;
        pixels[(y + x1) * WIDTH + (x + y1)] = r;
        pixels[(y + x1) * WIDTH + (x + y1) + 1] = g;
        pixels[(y + x1) * WIDTH + (x + y1) + 2] = b;
        pixels[(y - x1) * WIDTH + (x + y1)] = r;
        pixels[(y - x1) * WIDTH + (x + y1) + 1] = g;
        pixels[(y - x1) * WIDTH + (x + y1) + 2] = b;
    }
}

int main() {
    int x, y;

    // Background
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            pixels[y * WIDTH + x] = 0;
            pixels[y * WIDTH + x + 1] = 0;
            pixels[y * WIDTH + x + 2] = 0;
        }
    }

    // Eyes
    drawCircle(WIDTH / 2 - 100, HEIGHT / 2 - 50, 50, 255, 255, 255);
    drawCircle(WIDTH / 2 + 100, HEIGHT / 2 - 50, 50, 255, 255, 255);

    // Mouth
    drawLine(WIDTH / 2 - 50, HEIGHT / 2 + 50, WIDTH / 2 + 50, HEIGHT / 2 + 50, 0, 0, 0);

    // Body
    drawLine(WIDTH / 2, HEIGHT / 2 + 50, WIDTH / 2, HEIGHT, 0, 0, 0);

    // Arms
    drawLine(WIDTH / 2 - 100, HEIGHT / 2 + 100, WIDTH / 2 - 100, HEIGHT, 0, 0, 0);
    drawLine(WIDTH / 2 + 100, HEIGHT / 2 + 100, WIDTH / 2 + 100, HEIGHT, 0, 0, 0);

    // Legs
    drawLine(WIDTH / 2 - 50, HEIGHT, WIDTH / 2 - 50, HEIGHT + 100, 0, 0, 0);
    drawLine(WIDTH / 2 + 50, HEIGHT, WIDTH / 2 + 50, HEIGHT + 100, 0, 0, 0);

    // Save the image to a file
    FILE *file = fopen("shocked.ppm", "wb");
    fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixels, sizeof(unsigned char), WIDTH * HEIGHT * 4, file);
    fclose(file);

    return 0;
}