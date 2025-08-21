//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

void init(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void draw(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void drop(char board[ROWS][COLS], int x, int y) {
    if (y >= COLS - 1) {
        board[x][y] = 1;
    } else if (board[x][y + 1] == 0) {
        board[x][y] = 1;
        board[x][y + 1] = 1;
    }
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    init(board);

    int x, y, count = 0;
    while (count < DROPS) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (board[x][y] == 0) {
            drop(board, x, y);
            count++;
        }
    }

    draw(board);

    return 0;
}