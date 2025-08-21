//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define NUM_GENERATIONS 10

typedef struct {
    int alive;
    int generation;
} cell_t;

void initialize_board(cell_t *board) {
    srand(time(NULL));

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].alive = 1;
        board[i].generation = 0;
    }
}

void print_board(cell_t *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf(" ");
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i].alive) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void update_board(cell_t *board) {
    int num_alive = 0;
    int num_neighbors = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int neighbors = 0;

            if (i > 0 && board[i - 1].alive) {
                neighbors++;
            }
            if (i < BOARD_SIZE - 1 && board[i + 1].alive) {
                neighbors++;
            }
            if (j > 0 && board[i].alive) {
                neighbors++;
            }
            if (j < BOARD_SIZE - 1 && board[i].alive) {
                neighbors++;
            }

            if (board[i].alive) {
                if (neighbors < 2 || neighbors > 3) {
                    board[i].alive = 0;
                } else {
                    board[i].alive = 1;
                }
            } else {
                if (neighbors == 3) {
                    board[i].alive = 1;
                }
            }

            if (board[i].alive) {
                num_alive++;
            } else {
                num_neighbors++;
            }
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].generation++;
    }

    if (num_alive == 0) {
        board[0].alive = 1;
    }
}

int main() {
    cell_t board[BOARD_SIZE][BOARD_SIZE];
    initialize_board(board);

    for (int i = 0; i < NUM_GENERATIONS; i++) {
        print_board(board);
        update_board(board);
    }

    return 0;
}