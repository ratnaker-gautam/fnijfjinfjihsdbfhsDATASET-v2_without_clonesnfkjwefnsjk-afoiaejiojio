//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    int width;
    int height;
} PercolationBoard;

void print_board(PercolationBoard board) {
    for (int i = 0; i < board.height; i++) {
        for (int j = 0; j < board.width; j++) {
            printf("%d ", board.grid[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_location(int x, int y, PercolationBoard board) {
    if (x < 0 || x >= board.height || y < 0 || y >= board.width) {
        return false;
    }
    return board.grid[x][y] == 0;
}

void fill_grid_randomly(PercolationBoard *board, int num_open_cells) {
    int open_cells = 0;
    srand(time(NULL));

    while (open_cells < num_open_cells) {
        int x, y;

        do {
            x = rand() % board->height;
            y = rand() % board->width;
        } while (!is_valid_location(x, y, *board));

        board->grid[x][y] = 1;
        open_cells++;
    }
}

bool percolates(PercolationBoard board) {
    for (int i = 0; i < board.height; i++) {
        if (i == 0 && board.grid[i][0] == 1) {
            return true;
        }

        for (int j = 0; j < board.width; j++) {
            if (board.grid[i][j] == 1 && i > 0 && board.grid[i - 1][j] == 0) {
                board.grid[i][j] = -1;
                if (percolates(board)) {
                    return true;
                }
                board.grid[i][j] = 1;
            }
        }
    }

    return false;
}

int main() {
    PercolationBoard board = {
        .width = SIZE,
        .height = SIZE,
    };

    int num_open_cells = SIZE * SIZE / 2;

    fill_grid_randomly(&board, num_open_cells);

    printf("Initial state:\n");
    print_board(board);

    if (percolates(board)) {
        printf("Percolation occurs!\n");
    } else {
        printf("No percolation.\n");
    }

    return 0;
}