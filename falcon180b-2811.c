//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 100
#define NEIGHBOR_COUNT 8

void init_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

int count_neighbors(int board[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;
            count += board[nx][ny];
        }
    }
    return count;
}

void next_generation(int board[ROWS][COLS]) {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = count_neighbors(board, i, j);
            if (board[i][j] == 1 && count < 2) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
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

void print_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    init_board(board);
    while (1) {
        system("clear");
        print_board(board);
        next_generation(board);
        usleep(100000);
    }
    return 0;
}