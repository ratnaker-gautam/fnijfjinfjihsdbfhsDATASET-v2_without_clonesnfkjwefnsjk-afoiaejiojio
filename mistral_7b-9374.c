//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

typedef struct {
    int x, y;
} point;

bool site_is_empty(int board[][10], int row, int col) {
    return board[row][col] == -1;
}

void print_board(int board[][10], int width, int height) {
    int i, j;
    printf("*** WELCOME TO PERCOLATION SIMULATOR ****\n");
    printf("Width: %d, Height: %d\n", width, height);
    printf("-------------------------------------\n");
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%c ", site_is_empty(board, i, j) ? '.' : 'O');
        }
        printf("\n");
    }
}

bool add_drop(int board[][10], int row, int col, int width, int height) {
    if (row < 0 || row >= height || col < 0 || col >= width || board[row][col] != -1) {
        return false;
    }
    board[row][col] = 0;
    int neighbors = 0;

    if (row > 0 && site_is_empty(board, row - 1, col)) neighbors++;
    if (row < height - 1 && site_is_empty(board, row + 1, col)) neighbors++;
    if (col > 0 && site_is_empty(board, row, col - 1)) neighbors++;
    if (col < width - 1 && site_is_empty(board, row, col + 1)) neighbors++;

    if (neighbors > 0) {
        int i, j;
        point new_drop;
        new_drop.x = rand() % width;
        new_drop.y = rand() % height;
        while (site_is_empty(board, new_drop.y, new_drop.x)) {
            new_drop.x = rand() % width;
            new_drop.y = rand() % height;
        }
        add_drop(board, new_drop.y, new_drop.x, width, height);
    }
    return true;
}

bool percolates(int board[][10], int width, int height) {
    for (int i = 0; i < height; i++) {
        if (site_is_empty(board, i, 0)) {
            add_drop(board, i, 0, width, height);
            if (site_is_empty(board, height - 1, 0)) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    srand(time(NULL));
    int board[10][10];
    int width = 10, height = 10;
    int i;

    for (i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            board[i][j] = -1;
        }
    }

    print_board(board, width, height);

    if (percolates(board, width, height)) {
        printf("\n*** PERCOLATION OCCURED !!! ***\n");
    } else {
        printf("\n*** SORRY, NO PERCOLATION TODAY ***\n");
    }

    return 0;
}