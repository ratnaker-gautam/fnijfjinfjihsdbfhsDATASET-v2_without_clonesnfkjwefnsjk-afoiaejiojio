//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define NEIGHBORS 8
#define BORN 3
#define SURVIVE 2
#define DIE 3

void init_board(int board[HEIGHT][WIDTH])
{
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[HEIGHT][WIDTH])
{
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation(int board[HEIGHT][WIDTH])
{
    int new_board[HEIGHT][WIDTH];
    int i, j, count;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((i + k >= 0 && i + k < HEIGHT) && (j + l >= 0 && j + l < WIDTH)) {
                        count += board[(i + k) / 2][(j + l) / 2];
                    }
                }
            }
            if (board[i][j] == 1) {
                if (count < BORN) {
                    new_board[i][j] = 0;
                } else if (count > DIE) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = board[i][j];
                }
            } else {
                if (count == BORN) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = 0;
                }
            }
        }
    }
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main()
{
    int board[HEIGHT][WIDTH];
    init_board(board);
    int generation = 0;
    while (1) {
        print_board(board);
        printf("Generation %d\n", generation++);
        next_generation(board);
        usleep(100000);
    }
    return 0;
}