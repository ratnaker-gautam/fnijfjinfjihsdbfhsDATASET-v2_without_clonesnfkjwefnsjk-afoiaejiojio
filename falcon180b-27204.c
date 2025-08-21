//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define NEIGHBORS 8
#define ALIVE 1
#define DEAD 0

void init(int board[HEIGHT][WIDTH]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation(int board[HEIGHT][WIDTH]) {
    int i, j, neighbors;
    int new_board[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
                        neighbors += board[i + k][j + l];
                    }
                }
            }

            if (board[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    new_board[i][j] = DEAD;
                } else {
                    new_board[i][j] = ALIVE;
                }
            } else {
                if (neighbors == 3) {
                    new_board[i][j] = ALIVE;
                } else {
                    new_board[i][j] = DEAD;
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

int main() {
    int board[HEIGHT][WIDTH];
    init(board);

    while (1) {
        print_board(board);
        next_generation(board);
        usleep(100000);
    }

    return 0;
}