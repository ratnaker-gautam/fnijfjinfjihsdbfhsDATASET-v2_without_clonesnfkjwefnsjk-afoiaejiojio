//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define GENERATIONS 100

void init_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH]) {
                count++;
            }
        }
    }
    return count;
}

void next_generation(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (neighbors < 2) {
                new_board[i][j] = 0;
            } else if (neighbors > 3) {
                new_board[i][j] = 0;
            } else {
                new_board[i][j] = 1;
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
    srand(time(NULL));
    char board[HEIGHT][WIDTH];
    init_board(board);
    for (int i = 0; i < GENERATIONS; i++) {
        print_board(board);
        next_generation(board);
    }
    return 0;
}