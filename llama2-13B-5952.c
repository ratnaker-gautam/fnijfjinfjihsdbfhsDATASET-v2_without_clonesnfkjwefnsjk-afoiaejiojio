//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define CELL_SIZE 10
#define BOARD_SIZE (CELL_SIZE * CELL_SIZE)
#define MAX_GENERATIONS 100

typedef struct {
    int x;
    int y;
} cell_t;

typedef struct {
    cell_t cells[BOARD_SIZE];
} board_t;

board_t generate_random_board(void) {
    board_t board;
    int i;

    for (i = 0; i < BOARD_SIZE; i++) {
        int x = rand() % CELL_SIZE;
        int y = rand() % CELL_SIZE;
        board.cells[i].x = x;
        board.cells[i].y = y;
    }

    return board;
}

void draw_board(board_t board) {
    int i;
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("(%d, %d) ", board.cells[i].x, board.cells[i].y);
    }
    printf("\n");
}

void update_board(board_t *board) {
    int i;
    for (i = 0; i < BOARD_SIZE; i++) {
        cell_t cell = board->cells[i];
        if (cell.x < CELL_SIZE / 2) {
            if (cell.y % 2 == 0) {
                cell.x++;
            } else {
                cell.x--;
            }
        } else if (cell.y < CELL_SIZE / 2) {
            if (cell.x % 2 == 0) {
                cell.y++;
            } else {
                cell.y--;
            }
        }
    }
}

void print_board(board_t board) {
    int i;
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("(%d, %d) ", board.cells[i].x, board.cells[i].y);
    }
    printf("\n");
}

int main(void) {
    srand(time(NULL));

    board_t board = generate_random_board();
    draw_board(board);

    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        update_board(&board);
        print_board(board);

        if (rand() % 100 == 0) {
            board = generate_random_board();
        }
    }

    return 0;
}