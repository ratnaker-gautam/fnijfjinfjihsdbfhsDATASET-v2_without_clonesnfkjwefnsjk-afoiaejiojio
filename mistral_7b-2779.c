//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    int open_sites;
} PercolationBoard;

void print_board(PercolationBoard *board) {
    int i, j;
    printf(" Percolation Simulator - Board Size: %d x %d\n", SIZE, SIZE);
    printf("------------------------------------------\n");
    for (i = 0; i < SIZE; i++) {
        printf("|");
        for (j = 0; j < SIZE; j++) {
            printf("%2d ", board->grid[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
    }
    printf("------------------------------------------\n");
}

bool is_valid_position(PercolationBoard *board, int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        return false;
    return board->grid[row][col] == 0;
}

bool percolate(PercolationBoard *board, int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        return false;

    if (board->grid[row][col] != 0)
        return false;

    board->grid[row][col] = 1;
    board->open_sites++;

    if (row > 0 && board->grid[row - 1][col] == 0)
        percolate(board, row - 1, col);

    if (row < SIZE - 1 && board->grid[row + 1][col] == 0)
        percolate(board, row + 1, col);

    if (col > 0 && board->grid[row][col - 1] == 0)
        percolate(board, row, col - 1);

    if (col < SIZE - 1 && board->grid[row][col + 1] == 0)
        percolate(board, row, col + 1);

    return true;
}

bool simulation(PercolationBoard *board) {
    int i, j;

    srand(time(NULL));

    while (board->open_sites < (SIZE * SIZE)) {
        i = rand() % SIZE;
        j = rand() % SIZE;

        if (is_valid_position(board, i, j)) {
            percolate(board, i, j);
            print_board(board);
            printf("Open site at (%d, %d) - Total Open Sites: %d\n", i, j, board->open_sites);
        }
    }

    print_board(board);
    printf("Simulation Complete - Total Open Sites: %d\n", board->open_sites);
    return true;
}

int main() {
    PercolationBoard board;
    memset(&board, 0, sizeof(PercolationBoard));
    simulation(&board);
    return 0;
}