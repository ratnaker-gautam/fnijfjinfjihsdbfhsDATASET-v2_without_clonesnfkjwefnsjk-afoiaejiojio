//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int main() {
    int board[SIZE][SIZE];
    int i, j;
    int top = 0;
    int bottom = SIZE - 1;
    int left = 0;
    int right = SIZE - 1;
    int count = 0;
    int threshold = 3;

    // Initialize the board with walls
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 1;
        }
    }

    // Open the top and bottom walls
    board[0][0] = 0;
    board[SIZE - 1][SIZE - 1] = 0;

    // Randomly open some walls
    srand(time(NULL));
    for (i = 0; i < threshold; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        board[x][y] = 0;
        count++;
    }

    // Percolate the water
    while (count < SIZE * SIZE) {
        int x, y;
        int neighbors = 0;

        // Check the neighbors of each open cell
        for (i = -1; i <= 1; i++) {
            for (j = -1; j <= 1; j++) {
                if (i == 0 && j == 0)
                    continue;
                x = left + i;
                y = top + j;
                if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == 1) {
                    neighbors++;
                }
            }
        }

        // Percolate the water if the cell has three or more neighbors
        if (neighbors == 3) {
            board[left][top] = 0;
            count++;
        }

        // Move to the next open cell
        int k = 0;
        while (k < SIZE * SIZE && board[left][top] == 1) {
            left++;
            top++;
            k++;
        }
    }

    // Print the board
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }

    return 0;
}