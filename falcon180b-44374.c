//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define NEIGHBORS 8
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];
int next_board[ROWS][COLS];

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((x + i >= 0 && x + i < COLS) && (y + j >= 0 && y + j < ROWS)) {
                count += board[i + x][j + y];
            }
        }
    }
    next_board[x][y] = (count == 3 || count == 2 && board[x][y] == ALIVE);
}

void update_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                count_neighbors(i, j);
            }
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    while (1) {
        print_board();
        update_board();
        usleep(100000);
    }
    return 0;
}