//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POPULATION_DENSITY 0.5

int main() {
    int board[ROWS][COLS];
    int i, j;
    int population = 0;

    // Initialize the board with random living cells
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (rand() % 2 == 1) {
                board[i][j] = 1;
                population++;
            } else {
                board[i][j] = 0;
            }
        }
    }

    printf("Initial population: %d\n", population);

    // Simulate the Game of Life
    int next_board[ROWS][COLS];
    int next_population = 0;

    for (int generation = 0; generation < 100; generation++) {
        // Count living neighbors
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                int neighbors = 0;
                if (i > 0 && board[i-1][j] == 1) neighbors++;
                if (i < ROWS-1 && board[i+1][j] == 1) neighbors++;
                if (j > 0 && board[i][j-1] == 1) neighbors++;
                if (j < COLS-1 && board[i][j+1] == 1) neighbors++;

                if (neighbors == 3 && board[i][j] == 1) {
                    next_board[i][j] = 1;
                    next_population++;
                } else if (neighbors == 2 && board[i][j] == 1) {
                    next_board[i][j] = 1;
                } else if (neighbors == 3 && board[i][j] == 0) {
                    next_board[i][j] = 1;
                    next_population++;
                } else {
                    next_board[i][j] = 0;
                }
            }
        }

        // Copy the next board to the current board
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                board[i][j] = next_board[i][j];
            }
        }

        printf("Generation %d: Population = %d\n", generation+1, next_population);
    }

    return 0;
}