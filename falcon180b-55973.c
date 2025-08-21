//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50
#define POPULATION_DENSITY 30

void init_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 100 < POPULATION_DENSITY? 1 : 0;
        }
    }
}

void print_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[ROWS][COLS]) {
    int new_board[ROWS][COLS];
    int i, j, k, count;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    count += board[(i + k + ROWS) % ROWS][(j + l + COLS) % COLS];
                }
            }
            new_board[i][j] = (count == 3 || (count == 2 && board[i][j] == 1))? 1 : 0;
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    init_board(board);

    int alive_cells = 0;
    while (alive_cells > 0) {
        print_board(board);
        printf("\nAlive Cells: %d\n", alive_cells);
        next_generation(board);
        alive_cells = 0;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j] == 1) {
                    alive_cells++;
                }
            }
        }
    }

    return 0;
}