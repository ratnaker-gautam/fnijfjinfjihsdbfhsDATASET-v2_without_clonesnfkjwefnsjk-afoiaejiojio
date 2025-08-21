//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define NEIGHBORS 8

int board[ROWS][COLS];
int next_board[ROWS][COLS];

void init_board() {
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
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int i, int j) {
    int count = 0;
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            if (x == 0 && y == 0)
                continue;
            int n_i = i + x;
            int n_j = j + y;
            if (n_i >= 0 && n_i < ROWS && n_j >= 0 && n_j < COLS) {
                count += board[n_i][n_j];
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                next_board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                next_board[i][j] = 1;
            } else {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

int main() {
    init_board();
    print_board();
    for (int i = 0; i < 10; i++) {
        next_generation();
        print_board();
        sleep(1);
    }
    return 0;
}