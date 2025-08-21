//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 15

typedef struct {
    int r, g, b;
} Color;

typedef struct {
    Color canvas[HEIGHT][WIDTH];
} PixelArt;

void clearCanvas(PixelArt *art) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            art->canvas[y][x] = (Color){0, 0, 0}; // Set to black
        }
    }
}

void setPixel(PixelArt *art, int x, int y, Color color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        art->canvas[y][x] = color;
    } else {
        printf("Pixel out of bounds: (%d, %d)\n", x, y);
    }
}

void displayCanvas(PixelArt *art) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color c = art->canvas[y][x];
            printf("\033[48;2;%d;%d;%dm  \033[0m", c.r, c.g, c.b);
        }
        printf("\n");
    }
}

Color createColor(int r, int g, int b) {
    return (Color){r, g, b};
}

void drawRectangle(PixelArt *art, int x, int y, int width, int height, Color color) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            setPixel(art, x + j, y + i, color);
        }
    }
}

void drawCircle(PixelArt *art, int centerX, int centerY, int radius, Color color) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x*x + y*y <= radius*radius) {
                setPixel(art, centerX + x, centerY + y, color);
            }
        }
    }
}

int main() {
    PixelArt art;
    clearCanvas(&art);

    Color red = createColor(255, 0, 0);
    Color green = createColor(0, 255, 0);
    Color blue = createColor(0, 0, 255);
    Color yellow = createColor(255, 255, 0);
    Color purple = createColor(128, 0, 128);

    // Draw some rectangles
    drawRectangle(&art, 1, 1, 5, 3, red);
    drawRectangle(&art, 7, 1, 5, 7, green);
    
    // Draw a circle
    drawCircle(&art, 12, 8, 3, blue);
    
    // More shapes and designs
    drawRectangle(&art, 15, 1, 4, 4, yellow);
    drawCircle(&art, 2, 12, 2, purple);
    
    // Display the final artwork
    displayCanvas(&art);

    return 0;
}