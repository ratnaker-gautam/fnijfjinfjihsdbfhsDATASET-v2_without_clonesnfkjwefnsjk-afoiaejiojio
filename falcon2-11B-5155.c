//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

typedef struct {
    int row;
    int col;
    int val;
} Cell;

typedef struct {
    Cell cells[9];
    int num_cells;
} Board;

void* solve(void* board) {
    Board* b = (Board*)board;
    int success = 0;
    for (int i = 0; i < b->num_cells; i++) {
        for (int j = 0; j < b->num_cells; j++) {
            if (b->cells[i].val == 0) {
                for (int k = 1; k < 10; k++) {
                    if (check_validity(b, i, j, k)) {
                        b->cells[i].val = k;
                        success = 1;
                        break;
                    }
                }
                if (success) break;
            }
        }
        if (success) break;
    }
    pthread_exit(NULL);
}

int check_validity(Board* b, int row, int col, int val) {
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row && b->cells[i].col == col && b->cells[i].val == val)
            return 0;
    }
    int block_row = row - row % 3;
    int block_col = col - col % 3;
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == block_row && b->cells[i].col == block_col && b->cells[i].val == val)
            return 0;
    }
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row && b->cells[i].col == col + 1 && b->cells[i].val == val)
            return 0;
    }
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row + 1 && b->cells[i].col == col && b->cells[i].val == val)
            return 0;
    }
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row + 1 && b->cells[i].col == col + 1 && b->cells[i].val == val)
            return 0;
    }
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row - 1 && b->cells[i].col == col + 1 && b->cells[i].val == val)
            return 0;
    }
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row - 1 && b->cells[i].col == col && b->cells[i].val == val)
            return 0;
    }
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row && b->cells[i].col == col - 1 && b->cells[i].val == val)
            return 0;
    }
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row && b->cells[i].col == col && b->cells[i].val == val)
            return 0;
    }
    for (int i = 0; i < b->num_cells; i++) {
        if (b->cells[i].row == row && b->cells[i].col - 1 == col && b->cells[i].val == val)
            return 0;
    }
    return 1;
}

int main() {
    Board board;
    board.num_cells = 9;
    Cell cells[9];
    for (int i = 0; i < 9; i++) {
        cells[i].row = i / 3;
        cells[i].col = i % 3;
        cells[i].val = 0;
        board.cells[i] = cells[i];
    }
    int num_threads = 4;
    pthread_t threads[num_threads];
    Board* boards[num_threads];
    for (int i = 0; i < num_threads; i++) {
        boards[i] = &board;
        pthread_create(&threads[i], NULL, solve, boards[i]);
    }
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    for (int i = 0; i < 9; i++) {
        printf("%d ", board.cells[i].val);
    }
    printf("\n");
    return 0;
}