//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int board[ROWS][COLS];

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

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i == 1 && j == 0) || (i == 0 && j == 1) || (i == -1 && j == 0) || (i == 0 && j == -1)) {
                continue;
            }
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
            if (board[i][j] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    board[i][j] = 0;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    init_board();
    int generations = 0;
    while (1) {
        print_board();
        next_generation();
        generations++;
        printf("Generation %d\n", generations);
        fflush(stdout);
        usleep(500000);
    }
    return 0;
}