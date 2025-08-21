//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 30 // Height of the triangle
#define WIDTH (2 * HEIGHT) // Adjust width based on height for better shape

void clearScreen() {
    // Clearing the screen for a better visual representation
    system("clear || cls");
}

void drawTriangle(char canvas[HEIGHT][WIDTH], int height, int x, int y) {
    if (height < 1) return;
    
    // Draw the triangle at specified position (x, y)
    for (int i = 0; i < height; i++) {
        for (int j = 0; j <= i; j++) {
            canvas[y + i][x + j] = '*';
            canvas[y + i][x - j] = '*';
        }
    }
    
    // Recursive calls for the next smaller triangles
    drawTriangle(canvas, height - 1, x, y + height);
    drawTriangle(canvas, height - 1, x - height, y + height);
    drawTriangle(canvas, height - 1, x + height, y + height);
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    // A canvas to hold our masterpiece
    char canvas[HEIGHT][WIDTH];
    int initialHeight = HEIGHT / 3; // Initial height of the triangle for better structure
    initializeCanvas(canvas);
    
    printf("Generating the mystical Sierpiński Triangle...\n");
    drawTriangle(canvas, initialHeight, WIDTH / 2, 0);
    
    // Display the canvas with the triangle
    printCanvas(canvas);
    
    // Indicating completion of generation
    printf("The Sierpiński Triangle has been born! Press any key to exit...\n");
    getchar(); // Wait for the user to read the output
    return 0;
}