//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

// Define pixel colors
#define COLOR_BLACK  0
#define COLOR_WHITE  1
#define COLOR_RED    2
#define COLOR_GREEN  3
#define COLOR_BLUE   4

// Define pixel structure for our canvas
typedef struct {
    int color;
} Pixel;

Pixel canvas[HEIGHT][WIDTH];

void initializeCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x].color = COLOR_BLACK; // Start with a black canvas
        }
    }
}

void setPixel(int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x].color = color;
    }
}

void drawRectangle(int startX, int startY, int width, int height, int color) {
    for (int y = startY; y < startY + height; y++) {
        for (int x = startX; x < startX + width; x++) {
            setPixel(x, y, color);
        }
    }
}

void drawTriangle(int baseX, int baseY, int height, int color) {
    for (int y = 0; y < height; y++) {
        for (int x = baseX - y; x <= baseX + y; x++) {
            setPixel(x, baseY + y, color);
        }
    }
}

void drawCircle(int centerX, int centerY, int radius, int color) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x*x + y*y <= radius*radius) {
                setPixel(centerX + x, centerY + y, color);
            }
        }
    }
}

void renderCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (canvas[y][x].color) {
                case COLOR_BLACK: printf("  "); break;
                case COLOR_WHITE: printf("[]"); break;
                case COLOR_RED:   printf("##"); break;
                case COLOR_GREEN: printf("$$"); break;
                case COLOR_BLUE:  printf(".."); break;
                default:         printf("  "); break;
            }
        }
        printf("\n");
    }
}

void createSampleArt() {
    // Create a sample pixel art piece
    drawRectangle(5, 2, 30, 3, COLOR_WHITE);
    drawRectangle(15, 6, 10, 5, COLOR_RED);
    drawTriangle(20, 11, 5, COLOR_GREEN);
    drawCircle(30, 15, 4, COLOR_BLUE);
}

int main() {
    initializeCanvas();
    createSampleArt();
    renderCanvas();

    return 0;
}