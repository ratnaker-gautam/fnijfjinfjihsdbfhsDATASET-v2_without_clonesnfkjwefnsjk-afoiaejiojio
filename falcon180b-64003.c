//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 30
#define POPULATION 200

void init_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void count_neighbors(int board[ROWS][COLS], int x, int y, int count[9]) {
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int new_x = x + i;
            int new_y = y + j;
            if (new_x >= 0 && new_x < ROWS && new_y >= 0 && new_y < COLS) {
                count[0] += board[new_x][new_y];
            }
        }
    }
}

void next_generation(int board[ROWS][COLS]) {
    int new_board[ROWS][COLS];
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int count = 0;
            count_neighbors(board, i, j, count);
            if (board[i][j] == 1 && (count < 2 || count > 3))
                new_board[i][j] = 0;
            else if (board[i][j] == 0 && count == 3)
                new_board[i][j] = 1;
            else
                new_board[i][j] = board[i][j];
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    init_board(board);
    int count[9];
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("Cell (%d,%d) is alive\n", i, j);
            }
        }
    }
    int generation = 0;
    while (1) {
        print_board(board);
        printf("Generation %d\n", generation);
        next_generation(board);
        generation++;
        usleep(100000);
    }
    return 0;
}