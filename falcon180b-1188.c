//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define BOARD_SIZE (HEIGHT * WIDTH)

#define DEAD 0
#define ALIVE 1

int board[HEIGHT][WIDTH];

void init_board() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == DEAD) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, count = 0;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            count = 0;

            if (i > 0 && board[i - 1][j] == ALIVE) {
                count++;
            }

            if (i < HEIGHT - 1 && board[i + 1][j] == ALIVE) {
                count++;
            }

            if (j > 0 && board[i][j - 1] == ALIVE) {
                count++;
            }

            if (j < WIDTH - 1 && board[i][j + 1] == ALIVE) {
                count++;
            }

            if (board[i][j] == ALIVE && count < 2) {
                board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && count == 3) {
                board[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    int i = 0;

    init_board();

    while (1) {
        print_board();
        next_generation();
        i++;

        if (i == 10) {
            break;
        }
    }

    return 0;
}