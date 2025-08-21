//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    unsigned char r, g, b;
} RGB;

typedef struct {
    RGB pixels[WIDTH][HEIGHT];
} Image;

void drawCircle(Image *image, int x, int y, int radius, RGB color) {
    for (int i = -radius; i <= radius; i++) {
        for (int j = -radius; j <= radius; j++) {
            if (i * i + j * j <= radius * radius) {
                image->pixels[x + i][y + j] = color;
            }
        }
    }
}

void drawLine(Image *image, int x1, int y1, int x2, int y2, RGB color) {
    int dx = abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2;

    while (1) {
        image->pixels[x1][y1] = color;
        if (x1 == x2 && y1 == y2) break;
        int e2 = err;
        if (e2 > -dx) { err -= dy; x1 += sx; }
        if (e2 < dy) { err += dx; y1 += sy; }
    }
}

void drawTriangle(Image *image, int x1, int y1, int x2, int y2, int x3, int y3, RGB color) {
    drawLine(image, x1, y1, x2, y2, color);
    drawLine(image, x2, y2, x3, y3, color);
    drawLine(image, x3, y3, x1, y1, color);
}

void drawQuad(Image *image, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, RGB color) {
    drawLine(image, x1, y1, x2, y2, color);
    drawLine(image, x2, y2, x3, y3, color);
    drawLine(image, x3, y3, x4, y4, color);
    drawLine(image, x4, y4, x1, y1, color);
}

void drawRegularPolygon(Image *image, int x, int y, int radius, int sides, RGB color) {
    double angle = 2 * M_PI / sides;
    for (int i = 0; i < sides; i++) {
        int x2 = x + radius * cos(i * angle);
        int y2 = y + radius * sin(i * angle);
        drawLine(image, x, y, x2, y2, color);
        x = x2;
        y = y2;
    }
}

void drawStar(Image *image, int x, int y, int radius, int sides, RGB color) {
    double angle = 2 * M_PI / (2 * sides);
    for (int i = 0; i < sides; i++) {
        int x2 = x + radius * cos(i * angle);
        int y2 = y + radius * sin(i * angle);
        drawLine(image, x, y, x2, y2, color);
        x = x2;
        y = y2;
    }
}

int main() {
    Image image;

    // Draw a black background
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image.pixels[i][j] = (RGB) {0, 0, 0};
        }
    }

    // Draw a white circle
    drawCircle(&image, WIDTH / 2, HEIGHT / 2, 100, (RGB) {255, 255, 255});

    // Draw a red line
    drawLine(&image, 100, 100, 200, 200, (RGB) {255, 0, 0});

    // Draw a green triangle
    drawTriangle(&image, 100, 200, 200, 200, 150, 300, (RGB) {0, 255, 0});

    // Draw a blue quad
    drawQuad(&image, 200, 200, 300, 200, 300, 300, 200, 300, (RGB) {0, 0, 255});

    // Draw a yellow regular polygon
    drawRegularPolygon(&image, 300, 300, 100, 5, (RGB) {255, 255, 0});

    // Draw a magenta star
    drawStar(&image, 400, 400, 100, 5, (RGB) {255, 0, 255});

    // Save the image to a file
    FILE *file = fopen("image.ppm", "w");
    fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(file, "%d %d %d ", image.pixels[i][j].r, image.pixels[i][j].g, image.pixels[i][j].b);
        }
    }
    fclose(file);

    return 0;
}