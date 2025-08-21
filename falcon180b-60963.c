//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define BOARD_SIZE (WIDTH * HEIGHT)

enum {
    DEAD = 0,
    ALIVE = 1
};

int board[BOARD_SIZE];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = DEAD;
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i * WIDTH + j] == ALIVE) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        int alive_neighbors = 0;

        if (i > 0 && board[i - 1] == ALIVE) {
            alive_neighbors++;
        }
        if (i < BOARD_SIZE - 1 && board[i + 1] == ALIVE) {
            alive_neighbors++;
        }
        if (i % WIDTH > 0 && board[(i - 1) / WIDTH * WIDTH + i % WIDTH - 1] == ALIVE) {
            alive_neighbors++;
        }
        if (i % WIDTH < WIDTH - 1 && board[(i - 1) / WIDTH * WIDTH + i % WIDTH + 1] == ALIVE) {
            alive_neighbors++;
        }

        if (board[i] == ALIVE) {
            if (alive_neighbors < 2 || alive_neighbors > 3) {
                new_board[i] = DEAD;
            } else {
                new_board[i] = ALIVE;
            }
        } else {
            if (alive_neighbors == 3) {
                new_board[i] = ALIVE;
            } else {
                new_board[i] = DEAD;
            }
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    init_board();

    int generation = 0;

    while (1) {
        print_board();
        next_generation();
        generation++;

        if (generation == 10) {
            break;
        }
    }

    return 0;
}