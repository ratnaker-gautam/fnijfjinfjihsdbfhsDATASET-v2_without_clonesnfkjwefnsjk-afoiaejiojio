//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to draw a point on the screen
void drawPoint(int x, int y) {
    printf("\\ ");
}

// Function to draw a line segment
void drawLine(int x1, int y1, int x2, int y2) {
    printf("%d %d ", x1, y1);
    printf("%d %d ", x2, y2);
}

// Function to draw a triangle
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    drawLine(x1, y1, x2, y2);
    drawLine(x2, y2, x3, y3);
    drawLine(x3, y3, x1, y1);
}

// Function to draw the Sierpinski triangle
void drawSierpinskiTriangle(int size) {
    int x = 0;
    int y = 0;
    int x1, y1, x2, y2, x3, y3;

    // Set the triangle size
    size = size * size;

    // Draw the outer triangle
    drawTriangle(x, y, x + size, y + size, x + size * 2, y + size * 2);

    // Recursively draw the inner triangles
    for (int i = 0; i < size - 1; i++) {
        x1 = x + i * size / 2;
        y1 = y + i * size / 2;
        x2 = x1 + size / 2;
        y2 = y1 + size / 2;
        x3 = x2 + size / 2;
        y3 = y2 + size / 2;

        drawTriangle(x1, y1, x2, y2, x3, y3);
    }
}

int main() {
    int size = 5; // Size of the Sierpinski triangle

    // Draw the Sierpinski triangle
    drawSierpinskiTriangle(size);

    return 0;
}