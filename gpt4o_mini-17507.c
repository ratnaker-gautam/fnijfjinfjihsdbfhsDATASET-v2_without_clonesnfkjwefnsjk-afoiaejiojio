//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16
#define MAX_COLOR 255

typedef struct {
    unsigned char r, g, b;
} Color;

Color canvas[HEIGHT][WIDTH];

void initCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x].r = 0;
            canvas[y][x].g = 0;
            canvas[y][x].b = 0;
        }
    }
}

void setPixel(int x, int y, Color c) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = c;
    }
}

Color randomColor() {
    Color c;
    c.r = rand() % (MAX_COLOR + 1);
    c.g = rand() % (MAX_COLOR + 1);
    c.b = rand() % (MAX_COLOR + 1);
    return c;
}

void drawSquare(int x, int y, int size, Color c) {
    for (int j = -size; j <= size; j++) {
        for (int i = -size; i <= size; i++) {
            setPixel(x + i, y + j, c);
        }
    }
}

void drawCircle(int cx, int cy, int radius, Color c) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x*x + y*y <= radius*radius) {
                setPixel(cx + x, cy + y, c);
            }
        }
    }
}

void drawLine(int x1, int y1, int x2, int y2, Color c) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int step = dx > dy ? dx : dy;
    float xIncrement = dx / (float)step;
    float yIncrement = dy / (float)step;

    float x = x1;
    float y = y1;

    for (int i = 0; i <= step; i++) {
        setPixel((int)(x + 0.5), (int)(y + 0.5), c);
        x += xIncrement;
        y += yIncrement;
    }
}

void printCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (canvas[y][x].r == 0 && canvas[y][x].g == 0 && canvas[y][x].b == 0) {
                printf(".");  // Empty pixel
            } else {
                printf("#");  // Colored pixel
            }
        }
        printf("\n");
    }
}

void generatePixelArt() {
    srand(time(NULL));
    Color randomCol;

    // Add squares
    for (int i = 0; i < 5; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int size = rand() % 3 + 1; // Size between 1 and 3
        randomCol = randomColor();
        drawSquare(x, y, size, randomCol);
    }

    // Add circles
    for (int i = 0; i < 5; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int radius = rand() % 2 + 1; // Radius between 1 and 2
        randomCol = randomColor();
        drawCircle(x, y, radius, randomCol);
    }

    // Add lines
    for (int i = 0; i < 5; i++) {
        int x1 = rand() % WIDTH;
        int y1 = rand() % HEIGHT;
        int x2 = rand() % WIDTH;
        int y2 = rand() % HEIGHT;
        randomCol = randomColor();
        drawLine(x1, y1, x2, y2, randomCol);
    }
}

int main() {
    initCanvas();
    generatePixelArt();
    printCanvas();

    return 0;
}