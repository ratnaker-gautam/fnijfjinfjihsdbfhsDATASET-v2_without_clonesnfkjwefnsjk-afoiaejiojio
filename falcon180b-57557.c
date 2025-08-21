//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int board[HEIGHT][WIDTH];

void init_board() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = 0;

            if (i > 0 && board[i - 1][j]) {
                alive_neighbors++;
            }

            if (i < HEIGHT - 1 && board[i + 1][j]) {
                alive_neighbors++;
            }

            if (j > 0 && board[i][j - 1]) {
                alive_neighbors++;
            }

            if (j < WIDTH - 1 && board[i][j + 1]) {
                alive_neighbors++;
            }

            if (board[i][j]) {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_board[i][j] = 0;
                } else {
                    new_board[i][j] = 1;
                }
            } else {
                if (alive_neighbors == 3) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = 0;
                }
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    init_board();
    print_board();

    int generation = 0;

    while (1) {
        next_generation();
        print_board();
        generation++;

        if (generation == 10) {
            break;
        }
    }

    return 0;
}