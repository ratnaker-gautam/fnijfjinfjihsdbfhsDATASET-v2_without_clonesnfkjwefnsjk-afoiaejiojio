//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3
#define EMPTY '.'
#define FULL '*'

void init(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    if (board[x - 1][y] == FULL) count++;
    if (board[x + 1][y] == FULL) count++;
    if (board[x][y - 1] == FULL) count++;
    if (board[x][y + 1] == FULL) count++;
    return count;
}

void percolate(char board[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (board[x][y] == EMPTY) {
            board[x][y] = FULL;
            int neighbors = count_neighbors(board, x, y);
            if (neighbors >= THRESHOLD) {
                board[x][y] = EMPTY;
            }
        }
    }
}

int main() {
    char board[HEIGHT][WIDTH];
    init(board);
    percolate(board);
    print_board(board);
    return 0;
}