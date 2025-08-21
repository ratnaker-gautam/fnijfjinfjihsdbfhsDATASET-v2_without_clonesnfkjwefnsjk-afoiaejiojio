//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

int board[ROWS][COLS];
int next_board[ROWS][COLS];
int num_live_neighbors(int x, int y);

void init() {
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

int num_live_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < ROWS) && (y + j >= 0 && y + j < COLS)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int live_neighbors = num_live_neighbors(i, j);
            if (board[i][j] == 1 && (live_neighbors < 2 || live_neighbors > 3)) {
                next_board[i][j] = 0;
            } else if (board[i][j] == 0 && live_neighbors == 3) {
                next_board[i][j] = 1;
            } else {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

void copy_board(int src[ROWS][COLS], int dest[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

int main() {
    init();
    print_board();
    int generation = 0;
    while (1) {
        next_generation();
        copy_board(board, next_board);
        print_board();
        generation++;
        if (memcmp(board, next_board, sizeof(board)) == 0) {
            printf("Game over at generation %d\n", generation);
            break;
        }
    }
    return 0;
}