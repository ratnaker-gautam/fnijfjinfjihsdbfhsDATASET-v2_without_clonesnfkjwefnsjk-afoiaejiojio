//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

// Function prototypes
void init(int board[ROWS][COLS]);
int check_neighbors(int board[ROWS][COLS], int row, int col);
void print_board(int board[ROWS][COLS]);

int main() {
    int board[ROWS][COLS] = {0};
    srand(time(NULL));

    init(board);

    int drops = 0;
    while (drops < DROPS) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (board[row][col] == 0 && check_neighbors(board, row, col) == 0) {
            board[row][col] = 1;
            drops++;
        }
    }

    print_board(board);

    return 0;
}

void init(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

int check_neighbors(int board[ROWS][COLS], int row, int col) {
    int count = 0;
    if (row > 0 && board[row - 1][col] == 1) {
        count++;
    }
    if (col > 0 && board[row][col - 1] == 1) {
        count++;
    }
    if (row < ROWS - 1 && board[row + 1][col] == 1) {
        count++;
    }
    if (col < COLS - 1 && board[row][col + 1] == 1) {
        count++;
    }

    return count;
}

void print_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}