//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define MAX_AGE 5

int board[ROWS][COLS];

void init_board() {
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

int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (row + i >= 0 && row + i < ROWS) && (col + j >= 0 && col + j < COLS)) {
                count += board[row + i][col + j];
            }
        }
    }
    return count;
}

void next_generation() {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1 && neighbors < 2) {
                new_board[i][j] = 0;
            }
            else if (board[i][j] == 1 && neighbors > 3) {
                new_board[i][j] = 0;
            }
            else if (board[i][j] == 0 && neighbors == 3) {
                new_board[i][j] = 1;
            }
            else {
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

int main() {
    srand(time(NULL));
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        printf("\nGeneration %d\n", generation++);
        next_generation();
        usleep(100000);
    }
    return 0;
}