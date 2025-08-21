//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define CELL_SIZE 10
#define BOARD_SIZE (CELL_SIZE * CELL_SIZE)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[BOARD_SIZE];
} Board;

void init_board(Board* board) {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            board->cells[i * CELL_SIZE + j].x = i;
            board->cells[i * CELL_SIZE + j].y = j;
        }
    }
}

void update_board(Board* board) {
    int i, j, k;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            int neighbors = 0;

            // Check north neighbors
            if (i > 0) {
                neighbors += board->cells[i * CELL_SIZE + j - 1].x;
            }

            // Check south neighbors
            if (i < CELL_SIZE - 1) {
                neighbors += board->cells[i * CELL_SIZE + j + 1].x;
            }

            // Check west neighbors
            if (j > 0) {
                neighbors += board->cells[i * CELL_SIZE + j - 1].y;
            }

            // Check east neighbors
            if (j < CELL_SIZE - 1) {
                neighbors += board->cells[i * CELL_SIZE + j + 1].y;
            }

            // Update cell state based on neighbors
            if (neighbors < 2 && neighbors > 0) {
                board->cells[i * CELL_SIZE + j].x = 1;
            } else if (neighbors >= 2 && neighbors < 4) {
                board->cells[i * CELL_SIZE + j].x = 0;
            } else {
                board->cells[i * CELL_SIZE + j].x = 1;
            }
        }
    }
}

void print_board(Board* board) {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            printf("%d ", board->cells[i * CELL_SIZE + j].x);
        }
        printf("\n");
    }
}

int main() {
    Board board;

    init_board(&board);

    for (int i = 0; i < 100; i++) {
        update_board(&board);
        print_board(&board);
    }

    return 0;
}