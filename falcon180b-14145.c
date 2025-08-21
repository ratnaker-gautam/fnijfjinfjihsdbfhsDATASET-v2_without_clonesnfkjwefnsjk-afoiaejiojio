//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define VISIBLE '.'
#define INVISIBLE '*'
#define WATER '~'
#define DROPPED 'D'
#define DROPPED_ROW -1
#define DROPPED_COL -1
#define TOTAL_DROPS 1000

int main() {
    int board[ROWS][COLS];
    int drops = 0;
    int i, j;

    srand(time(NULL));

    // Initialize the board with invisible cells
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = INVISIBLE;
        }
    }

    // Drop water at the top row
    for (j = 0; j < COLS; j++) {
        board[0][j] = WATER;
    }

    // Drop water randomly
    while (drops < TOTAL_DROPS) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (board[row][col] == INVISIBLE) {
            board[row][col] = WATER;
            drops++;
        }
    }

    // Print the board
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == DROPPED) {
                printf("D");
            } else if (board[i][j] == WATER) {
                printf("~");
            } else {
                printf("%c", board[i][j]);
            }
        }
        printf("\n");
    }

    return 0;
}