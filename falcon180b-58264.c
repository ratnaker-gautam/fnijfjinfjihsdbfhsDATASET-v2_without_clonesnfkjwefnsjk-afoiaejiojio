//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

int main() {
    int board[SIZE][SIZE];
    int i, j, k, n, count = 0;
    srand(time(NULL));

    // Initialize the board with random numbers
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % SIZE;
        }
    }

    // Print the initial board
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Solve the Sudoku puzzle
    while (count < SIZE * SIZE) {
        i = rand() % SIZE;
        j = rand() % SIZE;

        // Check if the selected cell is empty
        if (board[i][j] == 0) {
            // Find a valid number to place in the cell
            n = 1;
            while (n <= SIZE &&!isValid(board, i, j, n)) {
                n++;
            }

            // Place the number in the cell
            board[i][j] = n;
            count++;
        }
    }

    // Print the solved board
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

// Function to check if a number is valid in a given cell
int isValid(int board[SIZE][SIZE], int i, int j, int n) {
    // Check row
    for (int k = 0; k < SIZE; k++) {
        if (board[i][k] == n) {
            return 0;
        }
    }

    // Check column
    for (int k = 0; k < SIZE; k++) {
        if (board[k][j] == n) {
            return 0;
        }
    }

    // Check 3x3 box
    int x = (i / 3) * 3;
    int y = (j / 3) * 3;
    for (int k = x; k < x + 3; k++) {
        for (int l = y; l < y + 3; l++) {
            if (board[k][l] == n) {
                return 0;
            }
        }
    }

    return 1;
}