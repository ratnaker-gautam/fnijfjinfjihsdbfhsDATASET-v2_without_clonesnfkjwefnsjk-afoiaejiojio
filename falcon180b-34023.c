//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

int board[ROWS][COLS];

void initialize_board() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = count_alive_neighbors(i, j);
            if (board[i][j] == 1 && alive_neighbors < 2) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 0 && alive_neighbors == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int count_alive_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int new_row = row + i;
            int new_col = col + j;
            if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && board[new_row][new_col] == 1) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    initialize_board();
    print_board();

    for (int i = 0; i < 10; i++) {
        next_generation();
        print_board();
        usleep(100000);
    }

    return 0;
}