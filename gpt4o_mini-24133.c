//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_HEIGHT 20

void drawLine(char canvas[MAX_HEIGHT][MAX_HEIGHT * 2], int height, int startX, int startY, int endX, int endY) {
    int dx = endX - startX;
    int dy = endY - startY;
    int step = dx > dy ? dx : dy;

    for (int i = 0; i <= step; i++) {
        int x = startX + (dx * i) / step;
        int y = startY + (dy * i) / step;
        if (x >= 0 && y >= 0 && x < MAX_HEIGHT * 2 && y < MAX_HEIGHT) {
            canvas[y][x] = '*';
        }
    }
}

void sierpinski(int height, int x, int y, char canvas[MAX_HEIGHT][MAX_HEIGHT * 2]) {
    if (height == 0) {
        // Draw a single triangle
        drawLine(canvas, height, x, y, x - 1, y + 1);
        drawLine(canvas, height, x + 1, y + 1, x - 1, y + 1);
        drawLine(canvas, height, x, y, x + 1, y + 1);
        return;
    }

    // Recursively call to draw smaller triangles
    sierpinski(height - 1, x, y, canvas);
    sierpinski(height - 1, x - (1 << (height - 1)), y + (1 << (height - 1)), canvas);
    sierpinski(height - 1, x + (1 << (height - 1)), y + (1 << (height - 1)), canvas);
}

void initializeCanvas(char canvas[MAX_HEIGHT][MAX_HEIGHT * 2]) {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_HEIGHT * 2; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void printCanvas(char canvas[MAX_HEIGHT][MAX_HEIGHT * 2]) {
    FILE *file = fopen("sierpinski_triangle.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        exit(1);
    }
    
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_HEIGHT * 2; j++) {
            fputc(canvas[i][j], file);
        }
        fputc('\n', file);
    }
    
    fclose(file);
}

int main() {
    char canvas[MAX_HEIGHT][MAX_HEIGHT * 2];
    initializeCanvas(canvas);

    // Start at the top of the canvas
    int startingX = MAX_HEIGHT; // horizontal center
    int startingY = 0;           // top of the triangle

    // Generate Sierpinski triangle of height 5
    sierpinski(5, startingX, startingY, canvas);
    
    // Print the canvas to a file
    printCanvas(canvas);
    
    printf("Sierpinski triangle generated and saved to sierpinski_triangle.txt\n");
    return 0;
}