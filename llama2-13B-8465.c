//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define BOARD_WIDTH (CELL_SIZE * 10)
#define BOARD_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

typedef struct {
    Cell cells[BOARD_WIDTH][BOARD_HEIGHT];
} Board;

void init_board(Board *board);
void update_board(Board *board);
void draw_board(Board *board);

int main() {
    srand(time(NULL));

    Board board;
    init_board(&board);

    for (int i = 0; i < 100; i++) {
        update_board(&board);
        draw_board(&board);
    }

    return 0;
}

void init_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board->cells[i][j].x = i * CELL_SIZE;
            board->cells[i][j].y = j * CELL_SIZE;
            board->cells[i][j].alive = rand() % 2;
        }
    }
}

void update_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            int alive_neighbors = 0;

            // Check north neighbor
            if (i > 0 && board->cells[i - 1][j].alive) {
                alive_neighbors++;
            }

            // Check south neighbor
            if (i < BOARD_WIDTH - 1 && board->cells[i + 1][j].alive) {
                alive_neighbors++;
            }

            // Check west neighbor
            if (j > 0 && board->cells[i][j - 1].alive) {
                alive_neighbors++;
            }

            // Check east neighbor
            if (j < BOARD_HEIGHT - 1 && board->cells[i][j + 1].alive) {
                alive_neighbors++;
            }

            board->cells[i][j].alive = (alive_neighbors == 2) || (alive_neighbors == 3);
        }
    }
}

void draw_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (board->cells[i][j].alive) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}