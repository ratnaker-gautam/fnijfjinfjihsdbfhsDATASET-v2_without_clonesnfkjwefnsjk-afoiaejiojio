//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50
#define POPULATION_DENSITY 0.5

void init_board(int board[ROWS][COLS])
{
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[ROWS][COLS])
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[ROWS][COLS])
{
    int new_board[ROWS][COLS];
    int i, j, k, count;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                if ((i + k >= 0) && (i + k < ROWS)) {
                    count += board[(i + k) / 2][j];
                }
            }
            for (k = -1; k <= 1; k++) {
                if ((j + k >= 0) && (j + k < COLS)) {
                    count += board[i][(j + k) / 2];
                }
            }
            if (board[i][j] == 1) {
                if (count < 2) {
                    new_board[i][j] = 0;
                } else if (count > 3) {
                    new_board[i][j] = 0;
                } else {
                    new_board[i][j] = 1;
                }
            } else {
                if (count == 3) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = 0;
                }
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main()
{
    int board[ROWS][COLS];
    int generation = 0;

    init_board(board);

    while (1) {
        print_board(board);
        printf("Generation %d\n", generation);
        next_generation(board);
        generation++;
        usleep(100000);
    }

    return 0;
}