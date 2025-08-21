//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define NEIGHBORS 8

int board[ROWS][COLS];
int next_board[ROWS][COLS];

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

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                count += board[nx][ny];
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

void game_of_life() {
    srand(time(NULL));
    init_board();
    int generations = 0;
    while (1) {
        print_board();
        next_generation();
        if (memcmp(board, next_board, sizeof(next_board)) == 0) {
            printf("Game over after %d generations\n", generations);
            break;
        }
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                board[i][j] = next_board[i][j];
            }
        }
        generations++;
    }
}

int main() {
    game_of_life();
    return 0;
}