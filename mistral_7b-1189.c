//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 20

typedef struct {
    int grid[SIZE][SIZE];
    int open_sites;
} PercolationBoard;

void print_board(PercolationBoard *board) {
    int i, j;
    printf("Percolation Simulation - Size %d x %d\n", SIZE, SIZE);
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board->grid[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_site(int row, int col, PercolationBoard *board) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE && board->grid[row][col] == 0;
}

void open_site(int row, int col, PercolationBoard *board) {
    if (is_valid_site(row, col, board)) {
        board->grid[row][col] = 1;
        board->open_sites++;

        int top = row - 1;
        if (top >= 0 && is_valid_site(top, col, board)) {
            board->grid[top][col] = 2;
            open_site(top, col, board);
        }

        int left = col - 1;
        if (left >= 0 && is_valid_site(row, left, board)) {
            board->grid[row][left] = 2;
            open_site(row, left, board);
        }

        int right = col + 1;
        if (right < SIZE && is_valid_site(row, right, board)) {
            board->grid[row][right] = 2;
            open_site(row, right, board);
        }
    }
}

int main() {
    srand(time(NULL));
    PercolationBoard *board = malloc(sizeof(PercolationBoard));

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->grid[i][j] = rand() % 2;
            if (board->grid[i][j] == 0) {
                board->open_sites++;
            }
        }
    }

    int row, col;
    printf("Enter a row and column to open a site (0-%d):\n", SIZE - 1);
    scanf("%d %d", &row, &col);

    open_site(row, col, board);
    print_board(board);

    free(board);
    return 0;
}