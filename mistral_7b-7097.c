//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define SIZE 25
#define SITE_PER_SQUARE 1

typedef struct {
    int x, y;
} Point;

bool is_valid(int board[SIZE][SIZE], int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return false;
    }
    if (board[x][y] == -1) {
        return false;
    }
    return true;
}

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

bool percolate(int board[SIZE][SIZE], int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return false;
    }
    if (board[x][y] == -1) {
        return false;
    }
    board[x][y] = -1;
    int sites_connected = 1;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            int x_new = x + i;
            int y_new = y + j;
            if (is_valid(board, x_new, y_new) && percolate(board, x_new, y_new)) {
                sites_connected++;
            }
        }
    }
    return sites_connected > 1;
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = rand() % 2;
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    int x, y;
    scanf("%d %d", &x, &y);

    if (!is_valid(board, x, y)) {
        printf("Invalid position\n");
        return 1;
    }

    if (percolate(board, x, y)) {
        printf("Percolation started from (%d, %d)\n", x, y);
    } else {
        printf("Cannot percolate from (%d, %d)\n", x, y);
    }

    printf("Board after percolation:\n");
    print_board(board);

    return 0;
}