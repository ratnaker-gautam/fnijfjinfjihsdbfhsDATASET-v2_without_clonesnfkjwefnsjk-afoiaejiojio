//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define BOARD_WIDTH (CELL_SIZE * 10)
#define BOARD_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[BOARD_WIDTH][BOARD_HEIGHT];
} Board;

void init_board(Board *board);
void update_board(Board *board);
void print_board(Board *board);

int main() {
    srand(time(NULL));

    Board board;
    init_board(&board);

    for (int i = 0; i < 100; i++) {
        update_board(&board);
        print_board(&board);
    }

    return 0;
}

void init_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            board->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void update_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            int aliveNeighbors = 0;
            int deadNeighbors = 0;

            // Check left neighbor
            if (i > 0 && board->cells[i - 1][j].x == 1) {
                aliveNeighbors++;
            } else {
                deadNeighbors++;
            }

            // Check right neighbor
            if (i < BOARD_WIDTH - 1 && board->cells[i + 1][j].x == 1) {
                aliveNeighbors++;
            } else {
                deadNeighbors++;
            }

            // Check top neighbor
            if (j > 0 && board->cells[i][j - 1].x == 1) {
                aliveNeighbors++;
            } else {
                deadNeighbors++;
            }

            // Check bottom neighbor
            if (j < BOARD_HEIGHT - 1 && board->cells[i][j + 1].x == 1) {
                aliveNeighbors++;
            } else {
                deadNeighbors++;
            }

            board->cells[i][j].x = (aliveNeighbors > deadNeighbors) ? 1 : 0;
        }
    }
}

void print_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            printf("%d ", board->cells[i][j].x);
        }
        printf("\n");
    }
}