//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CELL_SIZE 10
#define BOARD_SIZE (CELL_SIZE * CELL_SIZE)

typedef struct {
    int alive;
    int x;
    int y;
} cell_t;

typedef struct {
    cell_t cells[BOARD_SIZE];
} board_t;

void init_board(board_t *board) {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            board->cells[i * CELL_SIZE + j].alive = (i + j) % 2 == 0;
        }
    }
}

void print_board(board_t *board) {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (board->cells[i * CELL_SIZE + j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

void apply_rules(board_t *board) {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            int alive_neighbors = 0;

            if (i - 1 >= 0 && board->cells[i - 1 * CELL_SIZE + j].alive) {
                alive_neighbors++;
            }
            if (i + 1 < CELL_SIZE && board->cells[i + 1 * CELL_SIZE + j].alive) {
                alive_neighbors++;
            }
            if (j - 1 >= 0 && board->cells[i * CELL_SIZE + j - 1].alive) {
                alive_neighbors++;
            }
            if (j + 1 < CELL_SIZE && board->cells[i * CELL_SIZE + j + 1].alive) {
                alive_neighbors++;
            }

            board->cells[i * CELL_SIZE + j].alive = (alive_neighbors >= 2) || (alive_neighbors == 0 && board->cells[i * CELL_SIZE + j].alive);
        }
    }
}

int main() {
    srand(time(NULL));

    board_t board;
    init_board(&board);

    for (int i = 0; i < 100; i++) {
        apply_rules(&board);
        print_board(&board);
    }

    return 0;
}