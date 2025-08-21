//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CELL_SIZE 10
#define BOARD_WIDTH (CELL_SIZE * 10)
#define BOARD_HEIGHT (CELL_SIZE * 20)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[BOARD_WIDTH * BOARD_HEIGHT];
} Board;

void init_board(Board *board);
void update_board(Board *board);
void draw_board(Board *board);

int main() {
    srand(time(NULL));
    Board board;
    init_board(&board);
    for (int i = 0; i < 1000; i++) {
        update_board(&board);
    }
    draw_board(&board);
    return 0;
}

void init_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++) {
        board->cells[i].x = rand() % CELL_SIZE;
        board->cells[i].y = rand() % CELL_SIZE;
        if (rand() % 2) {
            board->cells[i].x += CELL_SIZE / 2;
            board->cells[i].y += CELL_SIZE / 2;
        }
    }
}

void update_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++) {
        Cell *cell = &board->cells[i];
        if (cell->x < CELL_SIZE / 2) {
            cell->x++;
            if (cell->x >= CELL_SIZE) {
                cell->x = 0;
            }
        } else if (cell->x > CELL_SIZE / 2) {
            cell->x--;
            if (cell->x < 0) {
                cell->x = CELL_SIZE - 1;
            }
        }
        if (cell->y < CELL_SIZE / 2) {
            cell->y++;
            if (cell->y >= CELL_SIZE) {
                cell->y = 0;
            }
        } else if (cell->y > CELL_SIZE / 2) {
            cell->y--;
            if (cell->y < 0) {
                cell->y = CELL_SIZE - 1;
            }
        }
        if (cell->x == cell->y) {
            cell->x = rand() % CELL_SIZE;
            cell->y = rand() % CELL_SIZE;
        }
    }
}

void draw_board(Board *board) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            printf("{%d, %d} ", board->cells[i * BOARD_HEIGHT + j].x,
                   board->cells[i * BOARD_HEIGHT + j].y);
        }
        printf("\n");
    }
}