//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define NEIGHBORS 8

void init_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(const char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", board[i][j] + '0');
        }
        printf("\n");
    }
}

int count_neighbors(const char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if ((i!= 0 || j!= 0) && board[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH]) {
                ++count;
            }
        }
    }
    return count;
}

void next_generation(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int neighbors = count_neighbors(board, i, j);
            if (neighbors == 2 || neighbors == 3) {
                new_board[i][j] = 1;
            } else if (neighbors == 3) {
                new_board[i][j] = 0;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    char board[HEIGHT][WIDTH];
    init_board(board);

    while (1) {
        print_board(board);
        next_generation(board);
        usleep(100000);
    }

    return 0;
}