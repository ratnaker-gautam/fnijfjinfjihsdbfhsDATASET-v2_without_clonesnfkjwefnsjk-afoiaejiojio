//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int width;
    int height;
    int **board;
} PercolationBoard;

bool is_full(int bitmask, int index) {
    return (bitmask & (1 << index));
}

void set_full(int *bitmask, int index) {
    *bitmask |= (1 << index);
}

PercolationBoard *create_board() {
    PercolationBoard *board = malloc(sizeof(PercolationBoard));
    board->width = WIDTH;
    board->height = HEIGHT;
    board->board = calloc(WIDTH, sizeof(int *));

    for (int i = 0; i < WIDTH; ++i) {
        board->board[i] = calloc(HEIGHT, sizeof(int));
    }

    return board;
}

void print_board(PercolationBoard *board) {
    for (int i = 0; i < board->height; ++i) {
        for (int j = 0; j < board->width; ++j) {
            printf("%d ", board->board[j][i]);
        }
        printf("\n");
    }
}

void percolate(PercolationBoard *board, int x, int y) {
    int index = y * board->width + x;

    if (x < 0 || x >= board->width || y < 0 || y >= board->height) {
        return;
    }

    if (!is_full(board->board[x][y], index)) {
        set_full(board->board[x][y], index);

        if (x > 0 && !is_full(board->board[x - 1][y], index - board->width)) {
            percolate(board, x - 1, y);
        }

        if (x < board->width - 1 && !is_full(board->board[x + 1][y], index + board->width)) {
            percolate(board, x + 1, y);
        }

        if (y > 0 && !is_full(board->board[x][y - 1], index - 1)) {
            percolate(board, x, y - 1);
        }

        if (y < board->height - 1 && !is_full(board->board[x][y + 1], index + 1)) {
            percolate(board, x, y + 1);
        }
    }
}

int main() {
    PercolationBoard *board = create_board();
    int x = 3, y = 3;

    board->board[x][y] = 1;
    percolate(board, x, y);
    print_board(board);

    free_percolation_board(board);

    return 0;
}

void free_percolation_board(PercolationBoard *board) {
    for (int i = 0; i < board->width; ++i) {
        free(board->board[i]);
    }

    free(board->board);
    free(board);
}