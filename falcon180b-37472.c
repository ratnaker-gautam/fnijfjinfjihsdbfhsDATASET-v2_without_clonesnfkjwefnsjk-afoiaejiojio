//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define MAX_AGE 5

int board[HEIGHT][WIDTH];

void init_board(void)
{
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(void)
{
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation(void)
{
    int i, j, neighbors;
    int new_board[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            neighbors = 0;

            if (i > 0 && board[i - 1][j] == 1) {
                neighbors++;
            }

            if (i < HEIGHT - 1 && board[i + 1][j] == 1) {
                neighbors++;
            }

            if (j > 0 && board[i][j - 1] == 1) {
                neighbors++;
            }

            if (j < WIDTH - 1 && board[i][j + 1] == 1) {
                neighbors++;
            }

            if (neighbors == 3 || (neighbors == 2 && board[i][j] == 1)) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main(void)
{
    srand(time(NULL));
    init_board();

    while (1) {
        print_board();
        next_generation();
        usleep(100000);
    }

    return 0;
}