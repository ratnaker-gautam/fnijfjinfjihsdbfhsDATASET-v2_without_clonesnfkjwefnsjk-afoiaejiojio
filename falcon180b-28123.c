//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void init_board(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            board[i][j] = '*';
        }
    }
}

void print_board(const char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));

    char board[ROWS][COLS];
    init_board(board);

    int matches = 0;
    int attempts = 0;

    while (matches < ROWS * COLS) {
        int row, col;
        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (board[row][col]!= '*');

        board[row][col] = (attempts % 2)? 'X' : 'O';
        ++attempts;

        if (attempts % 2 == 0) {
            int flag = 0;
            for (int i = 0; i < ROWS; ++i) {
                for (int j = 0; j < COLS; ++j) {
                    if (board[i][j]!= '*') {
                        if ((i == row && j == col) ||
                            (i == row && j == col + 1) ||
                            (i == row + 1 && j == col) ||
                            (i == row + 1 && j == col + 1)) {
                            board[i][j] = '*';
                            ++matches;
                            flag = 1;
                            break;
                        }
                    }
                }
                if (flag) break;
            }
        }

        print_board(board);
    }

    printf("Congratulations! You won in %d attempts.\n", attempts);

    return 0;
}