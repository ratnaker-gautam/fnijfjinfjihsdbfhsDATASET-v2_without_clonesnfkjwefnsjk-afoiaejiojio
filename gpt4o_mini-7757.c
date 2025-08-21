//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 32
#define HEIGHT 16
#define PIXEL '#'
#define SPACE ' '

void clearScreen() {
    // Use ANSI escape code to clear the screen
    printf("\033[H\033[J"); 
}

void drawPixel(int x, int y, char canvas[HEIGHT][WIDTH]) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = PIXEL;
    }
}

void drawLine(int x0, int y0, int x1, int y1, char canvas[HEIGHT][WIDTH]) {
    int dx = abs(x1 - x0);
    int dy = -abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy; 

    while (1) {
        drawPixel(x0, y0, canvas);
        if (x0 == x1 && y0 == y1) break;
        int err2 = err * 2;
        if (err2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (err2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void drawRectangle(int x, int y, int w, int h, char canvas[HEIGHT][WIDTH]) {
    drawLine(x, y, x + w - 1, y, canvas);
    drawLine(x, y + h - 1, x + w - 1, y + h - 1, canvas);
    drawLine(x, y, x, y + h - 1, canvas);
    drawLine(x + w - 1, y, x + w - 1, y + h - 1, canvas);
}

void fillRectangle(int x, int y, int w, int h, char canvas[HEIGHT][WIDTH]) {
    for (int i = y; i < y + h; ++i) {
        for (int j = x; j < x + w; ++j) {
            drawPixel(j, i, canvas);
        }
    }
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = SPACE;
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);
    
    // Draw the frame
    drawRectangle(0, 0, WIDTH, HEIGHT, canvas);

    // Draw a filled rectangle
    fillRectangle(5, 3, 10, 4, canvas);

    // Draw some lines
    drawLine(0, 0, WIDTH-1, HEIGHT-1, canvas);
    drawLine(WIDTH-1, 0, 0, HEIGHT-1, canvas);

    // Draw another rectangle
    drawRectangle(15, 5, 10, 6, canvas);

    // Final display
    clearScreen();
    displayCanvas(canvas);

    // Pause the program before exit
    printf("\nPress Enter to exit...");
    getchar();
    
    return 0;
}