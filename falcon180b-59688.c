//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 40
#define RANDOM_SEED 42

enum {
    EMPTY = 0,
    LIVE = 1
};

void init_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(const char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void randomize_board(char board[HEIGHT][WIDTH]) {
    srand(RANDOM_SEED);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2 == 0? LIVE : EMPTY;
        }
    }
}

void count_neighbors(const char board[HEIGHT][WIDTH], int x, int y, int *live_neighbors) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(y + i) % HEIGHT][(x + j) % WIDTH] == LIVE) {
                count++;
            }
        }
    }
    *live_neighbors = count;
}

void next_generation(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];
    init_board(new_board);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int live_neighbors = 0;
            count_neighbors(board, i, j, &live_neighbors);
            if (board[i][j] == LIVE) {
                if (live_neighbors < 2) {
                    new_board[i][j] = EMPTY;
                } else if (live_neighbors > 3) {
                    new_board[i][j] = EMPTY;
                } else {
                    new_board[i][j] = LIVE;
                }
            } else {
                if (live_neighbors == 3) {
                    new_board[i][j] = LIVE;
                }
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    char board[HEIGHT][WIDTH];
    randomize_board(board);
    while (1) {
        print_board(board);
        next_generation(board);
        usleep(100000);
    }
    return 0;
}