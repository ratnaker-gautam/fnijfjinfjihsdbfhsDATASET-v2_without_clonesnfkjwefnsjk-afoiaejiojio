//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define NEIGHBOURS 8

int board[ROWS][COLS];

void init_board()
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void draw_board()
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbours(int x, int y)
{
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((x + i >= 0 && x + i < COLS) && (y + j >= 0 && y + j < ROWS)) {
                count += board[y + j][x + i];
            }
        }
    }
    return count;
}

void next_generation()
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbours = count_neighbours(i, j);
            if (board[i][j]) {
                if (neighbours < 2) {
                    board[i][j] = 0;
                } else if (neighbours > 3) {
                    board[i][j] = 0;
                }
            } else {
                if (neighbours == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main()
{
    srand(time(NULL));
    init_board();

    int iterations = 0;
    while (iterations < 100) {
        draw_board();
        printf("Iteration %d\n", iterations);
        next_generation();
        iterations++;
        sleep(1);
    }

    return 0;
}