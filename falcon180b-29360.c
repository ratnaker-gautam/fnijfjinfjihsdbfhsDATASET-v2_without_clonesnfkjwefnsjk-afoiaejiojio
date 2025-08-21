//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define CELL_SIZE 10

int board[ROWS][COLS] = {0};

void init_board(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation(void)
{
    int i, j, k, count;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                if ((i + k >= 0) && (i + k < ROWS)) {
                    count += board[i + k][j];
                }
            }
            for (k = -1; k <= 1; k++) {
                if ((j + k >= 0) && (j + k < COLS)) {
                    count += board[i][j + k];
                }
            }
            if (board[i][j]) {
                if (count < 2) {
                    board[i][j] = 0;
                }
            } else {
                if (count == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main(void)
{
    srand(time(NULL));
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        printf("Generation %d\n", generation++);
        next_generation();
        usleep(100000);
    }
    return 0;
}