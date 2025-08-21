//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants to define the canvas dimensions
#define WIDTH 80
#define HEIGHT 20

// Canvas structure to hold pixel data
typedef struct {
    char pixels[HEIGHT][WIDTH];
} Canvas;

// Function to initialize the canvas
void initCanvas(Canvas *canvas) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas->pixels[y][x] = ' ';
        }
    }
}

// Function to draw a line using Bresenham's algorithm
void drawLine(Canvas *canvas, int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        if (x0 >= 0 && x0 < WIDTH && y0 >= 0 && y0 < HEIGHT) {
            canvas->pixels[y0][x0] = '*'; // Draw the pixel
        }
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

// Function to render the canvas to the console
void renderCanvas(const Canvas *canvas) {
    system("clear"); // Clear the screen for smooth rendering
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas->pixels[y][x]);
        }
        putchar('\n');
    }
}

// Function to draw a circle using midpoint algorithm
void drawCircle(Canvas *canvas, int x0, int y0, int radius) {
    int x = radius;
    int y = 0;
    int err = 0;

    while (x >= y) {
        if (x0 + x < WIDTH && y0 + y < HEIGHT) canvas->pixels[y0 + y][x0 + x] = '*';
        if (x0 + y < WIDTH && y0 + x < HEIGHT) canvas->pixels[y0 + x][x0 + y] = '*';
        if (x0 - y >= 0 && y0 + x < HEIGHT) canvas->pixels[y0 + x][x0 - y] = '*';
        if (x0 - x >= 0 && y0 + y < HEIGHT) canvas->pixels[y0 + y][x0 - x] = '*';
        if (x0 - x >= 0 && y0 - y >= 0) canvas->pixels[y0 - y][x0 - x] = '*';
        if (x0 - y >= 0 && y0 - x >= 0) canvas->pixels[y0 - x][x0 - y] = '*';
        if (x0 + y < WIDTH && y0 - x >= 0) canvas->pixels[y0 - x][x0 + y] = '*';
        if (x0 + x < WIDTH && y0 - y >= 0) canvas->pixels[y0 - y][x0 + x] = '*';
        
        y++;
        err += 1 + 2 * y;
        if (2 * (err - x) + 1 > 0) {
            x--;
            err += 1 - 2 * x;
        }
    }
}

// Main function to run the artistic display
int main() {
    Canvas canvas;
    initCanvas(&canvas);

    // Draw random lines and circles on the canvas
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int x0 = rand() % WIDTH;
        int y0 = rand() % HEIGHT;
        int x1 = rand() % WIDTH;
        int y1 = rand() % HEIGHT;
        drawLine(&canvas, x0, y0, x1, y1);
    }

    for (int i = 0; i < 5; i++) {
        int x0 = rand() % WIDTH;
        int y0 = rand() % HEIGHT;
        int radius = rand() % 5 + 1; // Radius between 1 and 5
        drawCircle(&canvas, x0, y0, radius);
    }

    // Render the final artistic piece
    renderCanvas(&canvas);
    
    // Wait for user input to exit
    printf("Press Enter to exit...");
    getchar();
    
    return 0;
}