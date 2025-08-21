//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 256
#define HEIGHT 256

// Pixel buffer
unsigned char buffer[WIDTH * HEIGHT];

// Color palette
unsigned char palette[][3] = {
    {0, 0, 0},  // Black
    {255, 255, 255},  // White
    {255, 0, 0},  // Red
    {0, 255, 0},  // Green
    {0, 0, 255},  // Blue
};

// Draw a line using Bresenham's algorithm
void drawLine(int x0, int y0, int x1, int y1, unsigned char color) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        buffer[y0 * WIDTH + x0] = color;
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

// Draw a circle using the midpoint algorithm
void drawCircle(int x, int y, int radius, unsigned char color) {
    int d = 1 - radius;
    int dx = 0;
    int dy = radius;

    while (dy >= dx) {
        buffer[(y - dy) * WIDTH + (x + dx)] = color;
        buffer[(y - dy) * WIDTH + (x - dx)] = color;
        buffer[(y + dy) * WIDTH + (x + dx)] = color;
        buffer[(y + dy) * WIDTH + (x - dx)] = color;
        buffer[(y + dx) * WIDTH + (x + dy)] = color;
        buffer[(y + dx) * WIDTH + (x - dy)] = color;
        buffer[(y - dx) * WIDTH + (x + dy)] = color;
        buffer[(y - dx) * WIDTH + (x - dy)] = color;
        dx++;
        if (d < 0) {
            d += 2 * dx + 1;
        }
        else {
            dy--;
            d += 2 * (dx - dy) + 1;
        }
    }
}

// Main function
int main() {
    // Initialize the pixel buffer
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        buffer[i] = 0;
    }

    // Draw a circle
    drawCircle(128, 128, 100, 1);

    // Draw a line
    drawLine(0, 0, WIDTH - 1, HEIGHT - 1, 2);

    // Draw a rectangle
    drawLine(0, 0, WIDTH - 1, 0, 3);
    drawLine(WIDTH - 1, 0, WIDTH - 1, HEIGHT - 1, 3);
    drawLine(WIDTH - 1, HEIGHT - 1, 0, HEIGHT - 1, 3);
    drawLine(0, HEIGHT - 1, 0, 0, 3);

    // Draw a triangle
    drawLine(WIDTH / 2, 0, 0, HEIGHT - 1, 4);
    drawLine(WIDTH / 2, 0, WIDTH - 1, HEIGHT - 1, 4);
    drawLine(0, HEIGHT - 1, WIDTH - 1, HEIGHT - 1, 4);

    // Write the pixel buffer to a PPM file
    FILE *file = fopen("image.ppm", "wb");
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(buffer, 1, WIDTH * HEIGHT, file);
    fclose(file);

    return 0;
}