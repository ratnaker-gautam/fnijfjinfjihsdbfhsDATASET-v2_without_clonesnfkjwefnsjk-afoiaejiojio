//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: Linus Torvalds
// A Linus Torvalds-style C Pattern Printing Extravaganza

#include <stdio.h>

int main(void)
{
    // Define the number of rows and columns
    int rows = 10;
    int cols = 10;

    // Create a 2D array to store the pattern
    int pattern[rows][cols];

    // Initialize the pattern with zeros
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            pattern[i][j] = 0;
        }
    }

    // Define the center of the pattern
    int center_row = rows / 2;
    int center_col = cols / 2;

    // Generate the spiral pattern
    int count = 1;
    int row = center_row;
    int col = center_col;
    int direction = 0; // 0: right, 1: down, 2: left, 3: up
    while (count <= rows * cols) {
        pattern[row][col] = count++;

        // Change direction based on the current position
        switch (direction) {
            case 0: // right
                if (col == cols - 1 || pattern[row][col + 1] != 0) {
                    direction = 1;
                    row++;
                } else {
                    col++;
                }
                break;
            case 1: // down
                if (row == rows - 1 || pattern[row + 1][col] != 0) {
                    direction = 2;
                    col--;
                } else {
                    row++;
                }
                break;
            case 2: // left
                if (col == 0 || pattern[row][col - 1] != 0) {
                    direction = 3;
                    row--;
                } else {
                    col--;
                }
                break;
            case 3: // up
                if (row == 0 || pattern[row - 1][col] != 0) {
                    direction = 0;
                    col++;
                } else {
                    row--;
                }
                break;
        }
    }

    // Print the pattern
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%3d ", pattern[i][j]);
        }
        printf("\n");
    }

    return 0;
}