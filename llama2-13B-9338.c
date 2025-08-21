//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdbool.h>

#define CELL_SIZE 10
#define BOARD_SIZE (CELL_SIZE * CELL_SIZE)

typedef struct {
    bool alive;
} cell_t;

cell_t board[BOARD_SIZE];

void init_board() {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            board[i * CELL_SIZE + j].alive = (i + j) % 2 == 0;
        }
    }
}

void update_board() {
    int i, j, next_alive;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            next_alive = board[i * CELL_SIZE + j].alive;

            if (next_alive) {
                if (i + j == 2) { // Check if cell is alive and has two alive neighbors
                    next_alive = (board[i * CELL_SIZE + j - 1].alive && board[i * CELL_SIZE + j + 1].alive);
                } else {
                    next_alive = false;
                }
            }

            board[i * CELL_SIZE + j].alive = next_alive;
        }
    }
}

void draw_board() {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (board[i * CELL_SIZE + j].alive) {
                printf("1");
            } else {
                printf("0");
            }
        }
        printf("\n");
    }
}

int main() {
    init_board();

    for (int i = 0; i < 100; i++) {
        update_board();
        draw_board();
    }

    return 0;
}