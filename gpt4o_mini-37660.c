//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 20
#define PI 3.14159265

// Function to draw a line using Bresenham's algorithm
void drawLine(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        if (x1 >= 0 && x1 < WIDTH && y1 >= 0 && y1 < HEIGHT) {
            canvas[y1][x1] = '*'; // mark the point
        }
        if (x1 == x2 && y1 == y2) break;
        int err2 = err * 2;
        if (err2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (err2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

// Function to draw a circle using Midpoint circle algorithm
void drawCircle(char canvas[HEIGHT][WIDTH], int xc, int yc, int r) {
    int x = r;
    int y = 0;
    int err = 0;

    while (x >= y) {
        if (xc + x < WIDTH && yc + y < HEIGHT) canvas[yc + y][xc + x] = '*';
        if (xc + y < WIDTH && yc + x < HEIGHT) canvas[yc + x][xc + y] = '*';
        if (xc - y >= 0 && yc + x < HEIGHT) canvas[yc + x][xc - y] = '*';
        if (xc - x >= 0 && yc + y < HEIGHT) canvas[yc + y][xc - x] = '*';
        if (xc - x >= 0 && yc - y >= 0) canvas[yc - y][xc - x] = '*';
        if (xc - y >= 0 && yc - x >= 0) canvas[yc - x][xc - y] = '*';
        if (xc + y < WIDTH && yc - x >= 0) canvas[yc - x][xc + y] = '*';
        if (xc + x < WIDTH && yc - y >= 0) canvas[yc - y][xc + x] = '*';
        y++;
        err += 1 + 2 * y;
        if (2 * err >= 2 * x) {
            x--;
            err -= 2 * x + 1;
        }
    }
}

// Function to clear the canvas
void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

// Function to print the canvas
void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    // Clear the canvas
    clearCanvas(canvas);
    
    // Draw geometric patterns
    drawCircle(canvas, WIDTH / 2, HEIGHT / 2, 8); // Circle
    drawLine(canvas, 0, 0, WIDTH - 1, HEIGHT - 1); // Diagonal Line
    drawLine(canvas, 0, HEIGHT - 1, WIDTH - 1, 0); // Anti-Diagonal Line
    
    // Draw a square
    for (int i = 10; i < 20; i++) {
        canvas[5][i] = '*'; // Top Line
        canvas[15][i] = '*'; // Bottom Line
    }
    for (int i = 5; i <= 15; i++) {
        canvas[i][10] = '*'; // Left Line
        canvas[i][19] = '*'; // Right Line
    }

    // Draw another circle for an artistic effect
    drawCircle(canvas, 30, 10, 5);

    // Print the canvas
    printCanvas(canvas);
    
    return 0;
}