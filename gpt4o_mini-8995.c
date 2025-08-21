//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void draw_sierpinski(int level, int row, int col, char **canvas, int size) {
    if (level == 0) {
        canvas[row][col] = '*'; // Base case: draw a star at the given position
    } else {
        // Recur for the three sections of the triangle
        draw_sierpinski(level - 1, row, col, canvas, size);                           // Top triangle
        draw_sierpinski(level - 1, row + (int)pow(2, level - 1), col - (int)pow(2, level - 1), canvas, size); // Bottom left triangle
        draw_sierpinski(level - 1, row + (int)pow(2, level - 1), col + (int)pow(2, level - 1), canvas, size); // Bottom right triangle
    }
}

void print_canvas(char **canvas, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size * 2 - 1; j++) {
            if (canvas[i][j] == '*') {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    int level;
    printf("Enter the level of Sierpinski triangle (0-6): ");
    scanf("%d", &level);

    if (level < 0 || level > 6) {
        printf("Please enter a level between 0 and 6.\n");
        return 1;
    }

    // Calculate the required size of the canvas
    int size = (int)pow(2, level); // Size of the canvas based on level
    char **canvas = (char **)malloc(size * sizeof(char *));
    for (int i = 0; i < size; i++) {
        canvas[i] = (char *)malloc((size * 2 - 1) * sizeof(char));
        for (int j = 0; j < size * 2 - 1; j++) {
            canvas[i][j] = ' '; // Initialize as empty space
        }
    }

    // Start recursive drawing
    draw_sierpinski(level, 0, size - 1, canvas, size);

    // Print the canvas
    print_canvas(canvas, size);

    // Free allocated memory
    for (int i = 0; i < size; i++) {
        free(canvas[i]);
    }
    free(canvas);

    return 0;
}