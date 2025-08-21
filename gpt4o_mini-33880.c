//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' '; // Fill with space
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char pixelChar) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = pixelChar; // Set the pixel character
    }
}

void drawLine(char canvas[HEIGHT][WIDTH], int x0, int y0, int x1, int y1, char pixelChar) {
    int dx = abs(x1 - x0), dy = abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;

    while (1) {
        drawPixel(canvas, x0, y0, pixelChar);
        if (x0 == x1 && y0 == y1) break;
        int err2 = err * 2;
        if (err2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (err2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void drawRectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height, char pixelChar) {
    drawLine(canvas, x, y, x + width - 1, y, pixelChar);
    drawLine(canvas, x + width - 1, y, x + width - 1, y + height - 1, pixelChar);
    drawLine(canvas, x + width - 1, y + height - 1, x, y + height - 1, pixelChar);
    drawLine(canvas, x, y + height - 1, x, y, pixelChar);
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    initializeCanvas(canvas);
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void generateRandomArt(char canvas[HEIGHT][WIDTH]) {
    srand(time(NULL));
    int shapeCount = rand() % 10 + 5; // Random number of shapes between 5 and 15

    for (int i = 0; i < shapeCount; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int width = rand() % (WIDTH / 4) + 1; // Random width
        int height = rand() % (HEIGHT / 4) + 1; // Random height
        char pixelChar = '@' + (rand() % 126); // Random character in printable range

        if (rand() % 2) {
            drawRectangle(canvas, x, y, width, height, pixelChar); // Draw rectangle
        } else {
            drawLine(canvas, x, y, x + width, y + height, pixelChar); // Draw line
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    clearCanvas(canvas);
    
    generateRandomArt(canvas);
    displayCanvas(canvas);
    
    return 0;
}