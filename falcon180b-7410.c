//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50

int board[MAX_ROWS][MAX_COLS];
int rows, cols;

void init_board() {
    srand(time(NULL));
    rows = rand() % MAX_ROWS + 1;
    cols = rand() % MAX_COLS + 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int count = 0;
            if (i > 0 && board[i - 1][j]) count++;
            if (i < rows - 1 && board[i + 1][j]) count++;
            if (j > 0 && board[i][j - 1]) count++;
            if (j < cols - 1 && board[i][j + 1]) count++;
            if (count == 1) new_board[i][j] = 1;
            else if (count == 2) new_board[i][j] = board[i][j];
            else new_board[i][j] = 0;
        }
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    init_board();
    int iterations = 0;
    while (iterations < 100) {
        printf("Generation %d:\n", iterations + 1);
        print_board();
        next_generation();
        iterations++;
        usleep(100000);
    }
    return 0;
}