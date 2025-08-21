//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50
#define MAX_CELLS (MAX_ROWS * MAX_COLS)

int board[MAX_ROWS][MAX_COLS];
int next_board[MAX_ROWS][MAX_COLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int neighbors = 0;
            if (i > 0 && board[i - 1][j]) neighbors++;
            if (i < MAX_ROWS - 1 && board[i + 1][j]) neighbors++;
            if (j > 0 && board[i][j - 1]) neighbors++;
            if (j < MAX_COLS - 1 && board[i][j + 1]) neighbors++;
            if (i > 0 && j > 0 && board[i - 1][j - 1]) neighbors++;
            if (i > 0 && j < MAX_COLS - 1 && board[i - 1][j + 1]) neighbors++;
            if (i < MAX_ROWS - 1 && j > 0 && board[i + 1][j - 1]) neighbors++;
            if (i < MAX_ROWS - 1 && j < MAX_COLS - 1 && board[i + 1][j + 1]) neighbors++;
            next_board[i][j] = (neighbors == 3 || (neighbors == 2 && board[i][j]));
        }
    }
}

int main() {
    init();
    while (1) {
        print_board();
        next_generation();
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                board[i][j] = next_board[i][j];
            }
        }
    }
    return 0;
}