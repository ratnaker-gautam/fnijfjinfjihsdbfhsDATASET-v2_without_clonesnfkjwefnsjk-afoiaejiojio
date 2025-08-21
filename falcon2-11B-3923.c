//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_WIDTH 50
#define BOARD_HEIGHT 50
#define LIVING_CELL 1
#define DEAD_CELL 0

typedef struct {
    int width;
    int height;
    int cells[BOARD_WIDTH][BOARD_HEIGHT];
} board_t;

void initialize_board(board_t *board) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board->cells[i][j] = (rand() % 2) == 0? LIVING_CELL : DEAD_CELL;
        }
    }
}

void print_board(board_t *board) {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            printf("%d ", board->cells[i][j]);
        }
        printf("\n");
    }
}

int is_alive(board_t *board, int i, int j) {
    int alive_neighbors = 0;
    int row_min = (i - 1) < 0? 0 : i - 1;
    int row_max = (i + 1) > BOARD_WIDTH - 1? BOARD_WIDTH - 1 : i + 1;
    int col_min = (j - 1) < 0? 0 : j - 1;
    int col_max = (j + 1) > BOARD_HEIGHT - 1? BOARD_HEIGHT - 1 : j + 1;
    for (int k = row_min; k <= row_max; k++) {
        for (int l = col_min; l <= col_max; l++) {
            if (k!= i || l!= j) {
                if (board->cells[k][l] == LIVING_CELL) {
                    alive_neighbors++;
                }
            }
        }
    }
    return alive_neighbors == 2 || alive_neighbors == 3;
}

void next_generation(board_t *board) {
    board->cells[0][0] = LIVING_CELL;
    board->cells[0][1] = LIVING_CELL;
    board->cells[1][0] = LIVING_CELL;
    board->cells[1][1] = LIVING_CELL;
    for (int i = 1; i < BOARD_WIDTH - 1; i++) {
        board->cells[i][0] = LIVING_CELL;
        board->cells[i][1] = LIVING_CELL;
    }
    for (int i = 1; i < BOARD_HEIGHT - 1; i++) {
        board->cells[0][i] = LIVING_CELL;
        board->cells[BOARD_WIDTH - 1][i] = LIVING_CELL;
    }
    for (int i = 1; i < BOARD_WIDTH - 1; i++) {
        for (int j = 1; j < BOARD_HEIGHT - 1; j++) {
            if (is_alive(board, i, j)) {
                board->cells[i][j] = LIVING_CELL;
            } else {
                board->cells[i][j] = DEAD_CELL;
            }
        }
    }
}

int main() {
    board_t board;
    initialize_board(&board);
    print_board(&board);
    next_generation(&board);
    print_board(&board);
    next_generation(&board);
    print_board(&board);
    return 0;
}