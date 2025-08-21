//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16

typedef struct {
    char pixel;
    int red;
    int green;
    int blue;
} Pixel;

Pixel canvas[HEIGHT][WIDTH];

void initializeCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x].pixel = ' ';
            canvas[y][x].red = 0;
            canvas[y][x].green = 0;
            canvas[y][x].blue = 0;
        }
    }
}

void setPixel(int x, int y, char pixel, int red, int green, int blue) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x].pixel = pixel;
        canvas[y][x].red = red;
        canvas[y][x].green = green;
        canvas[y][x].blue = blue;
    }
}

void drawHeart() {
    setPixel(10, 5, '*', 255, 0, 0);
    setPixel(11, 5, '*', 255, 0, 0);
    setPixel(9, 6, '*', 255, 0, 0);
    setPixel(12, 6, '*', 255, 0, 0);
    setPixel(8, 7, '*', 255, 0, 0);
    setPixel(13, 7, '*', 255, 0, 0);
    setPixel(7, 8, '*', 255, 0, 0);
    setPixel(14, 8, '*', 255, 0, 0);
    setPixel(6, 9, '*', 255, 0, 0);
    setPixel(15, 9, '*', 255, 0, 0);
    setPixel(5, 10, '*', 255, 0, 0);
    setPixel(16, 10, '*', 255, 0, 0);
    setPixel(6, 11, '*', 255, 0, 0);
    setPixel(15, 11, '*', 255, 0, 0);
}

void drawSquare(int x, int y) {
    for (int dx = 0; dx < 3; dx++) {
        for (int dy = 0; dy < 3; dy++) {
            setPixel(x + dx, y + dy, '#', 0, 255, 0);
        }
    }
}

void drawCircle(int centerX, int centerY, int radius) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                setPixel(centerX + x, centerY + y, '@', 0, 0, 255);
            }
        }
    }
}

void displayCanvas() {
    printf("\033[H\033[J"); // Clear the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Pixel p = canvas[y][x];
            if (p.red == 255 && p.green == 0 && p.blue == 0) {
                printf("\033[31m%c\033[0m", p.pixel); // Red
            } else if (p.red == 0 && p.green == 255 && p.blue == 0) {
                printf("\033[32m%c\033[0m", p.pixel); // Green
            } else if (p.red == 0 && p.green == 0 && p.blue == 255) {
                printf("\033[34m%c\033[0m", p.pixel); // Blue
            } else {
                printf("%c", p.pixel); // Default
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initializeCanvas();

    drawHeart();
    drawSquare(20, 4);
    drawCircle(15, 12, 3);

    while (1) {
        displayCanvas();
        usleep(100000); // Refresh every 100 ms
    }

    return 0;
}