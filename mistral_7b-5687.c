//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define WIDTH 50
#define HEIGHT 50

typedef struct {
    int x, y;
} Point;

typedef bool (*CellFn)(int x, int y, int neighbors);

bool born(int x, int y, int neighbors) {
    return neighbors == 3;
}

bool survive(int x, int y, int neighbors) {
    return neighbors == 2 || neighbors == 3;
}

void print_board(int board[WIDTH][HEIGHT], CellFn cell_fn) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(x, y, board);
            if (cell_fn(x, y, neighbors))
                printf("*");
            else
                printf(".");
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y, int board[WIDTH][HEIGHT]) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx, ny = y + dy;
            if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) continue;
            count += board[nx][ny];
        }
    }
    return count;
}

int main() {
    int board[WIDTH][HEIGHT] = {0};

    // Initialize board with some live cells
    board[10][10] = 1;
    board[11][10] = 1;
    board[10][11] = 1;

    print_board(board, born);

    for (int step = 0; step < 10; step++) {
        int new_board[WIDTH][HEIGHT] = {0};

        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                int neighbors = count_neighbors(x, y, board);
                if (survive(x, y, neighbors))
                    new_board[x][y] = board[x][y];
                else if (born(x, y, neighbors))
                    new_board[x][y] = 1;
            }
        }

        memcpy(board, new_board, WIDTH * HEIGHT * sizeof(int));
    }

    print_board(board, survive);

    return 0;
}