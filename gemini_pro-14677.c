//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 48
#define SCALE 4

typedef struct {
    unsigned char r, g, b;
} Color;

typedef struct {
    Color pixels[WIDTH * HEIGHT];
} Image;

Image image;

void clearImage() {
    memset(image.pixels, 0, sizeof(image.pixels));
}

void setPixel(int x, int y, Color color) {
    image.pixels[y * WIDTH + x] = color;
}

void drawLine(int x0, int y0, int x1, int y1, Color color) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2;
    while (1) {
        setPixel(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        int e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 < dy) { err += dx; y0 += sy; }
    }
}

void drawCircle(int x0, int y0, int radius, Color color) {
    int x = radius, y = 0;
    int err = 0;
    while (x >= y) {
        setPixel(x0 + x, y0 + y, color);
        setPixel(x0 - x, y0 + y, color);
        setPixel(x0 + x, y0 - y, color);
        setPixel(x0 - x, y0 - y, color);
        err += 1 + 2 * y;
        y += err >= 0 ? 1 : 0;
        err -= 2 * x - 2;
        x -= err >= 0 ? 1 : 0;
    }
}

void drawSquare(int x0, int y0, int size, Color color) {
    drawLine(x0, y0, x0 + size, y0, color);
    drawLine(x0 + size, y0, x0 + size, y0 + size, color);
    drawLine(x0 + size, y0 + size, x0, y0 + size, color);
    drawLine(x0, y0 + size, x0, y0, color);
}

void render() {
    int i, j;
    for (j = 0; j < HEIGHT; j++) {
        for (i = 0; i < WIDTH; i++) {
            Color color = image.pixels[j * WIDTH + i];
            printf("\x1b[48;2;%d;%d;%dm  ", color.r, color.g, color.b);
        }
        printf("\n");
    }
    printf("\x1b[0m");
}

int main() {
    clearImage();

    // Draw a heart
    drawCircle(WIDTH / 2, HEIGHT / 2 - 10, 15, (Color){255, 0, 0});
    drawCircle(WIDTH / 2 - 15, HEIGHT / 2, 15, (Color){255, 0, 0});
    drawCircle(WIDTH / 2 + 15, HEIGHT / 2, 15, (Color){255, 0, 0});
    drawLine(WIDTH / 2 - 20, HEIGHT / 2 + 15, WIDTH / 2 + 20, HEIGHT / 2 + 15, (Color){255, 0, 0});

    // Draw a smiley face
    drawCircle(WIDTH / 2, HEIGHT / 2, 15, (Color){255, 255, 0});
    drawCircle(WIDTH / 2 - 5, HEIGHT / 2 - 5, 3, (Color){0, 0, 0});
    drawCircle(WIDTH / 2 + 5, HEIGHT / 2 - 5, 3, (Color){0, 0, 0});
    drawLine(WIDTH / 2 - 7, HEIGHT / 2 + 5, WIDTH / 2 + 7, HEIGHT / 2 + 5, (Color){0, 0, 0});

    // Draw a tree
    drawLine(WIDTH / 2, HEIGHT - 15, WIDTH / 2, HEIGHT, (Color){0, 128, 0});
    drawCircle(WIDTH / 2 - 5, HEIGHT - 15, 10, (Color){0, 128, 0});
    drawCircle(WIDTH / 2, HEIGHT - 25, 10, (Color){0, 128, 0});
    drawCircle(WIDTH / 2 + 5, HEIGHT - 15, 10, (Color){0, 128, 0});

    // Draw a house
    drawSquare(WIDTH / 2 - 10, HEIGHT - 10, 20, (Color){128, 128, 128});
    drawLine(WIDTH / 2 - 10, HEIGHT - 10, WIDTH / 2 + 10, HEIGHT - 10, (Color){0, 0, 0});
    drawLine(WIDTH / 2 + 10, HEIGHT - 10, WIDTH / 2 + 10, HEIGHT, (Color){0, 0, 0});
    drawCircle(WIDTH / 2, HEIGHT - 10, 5, (Color){0, 0, 0});

    // Render the image
    render();

    return 0;
}