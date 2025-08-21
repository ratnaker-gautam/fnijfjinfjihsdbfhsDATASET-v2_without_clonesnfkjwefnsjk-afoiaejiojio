//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define DROPS 1000

int board[ROWS][COLS];
int num_drops;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void draw_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    if (row > 0 && board[row - 1][col] == 1) count++;
    if (col > 0 && board[row][col - 1] == 1) count++;
    if (row < ROWS - 1 && board[row + 1][col] == 1) count++;
    if (col < COLS - 1 && board[row][col + 1] == 1) count++;
    return count;
}

int percolate(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return 0;
    if (board[row][col] == 1) {
        board[row][col] = 2;
        num_drops++;
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));
    init_board();

    for (int i = 0; i < DROPS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (percolate(row, col)) {
            draw_board();
        }
    }

    printf("Number of drops: %d\n", num_drops);
    return 0;
}