//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: energetic
#include <stdio.h>
#define ROW 5
#define COLUMN 5

int main() {

    // Initialize a 2D array to store the pattern
    char pattern[ROW][COLUMN];

    // Fill the array with spaces
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COLUMN; j++) {
            pattern[i][j] = ' ';
        }
    }

    // Set the character to be printed in the pattern
    char character = '*';

    // Set the starting position of the pattern
    int row = 0, column = 0;

    // Print the pattern
    while (row < ROW && column < COLUMN) {

        // Print the character
        pattern[row][column] = character;

        // Move to the next position
        row++;
        column++;

        // Check if the end of the row has been reached
        if (row == ROW) {
            row = 0;
            column++;
        }

        // Check if the end of the column has been reached
        if (column == COLUMN) {
            column = 0;
            row++;
        }
    }

    // Print the pattern
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COLUMN; j++) {
            printf("%c", pattern[i][j]);
        }
        printf("\n");
    }

    return 0;
}