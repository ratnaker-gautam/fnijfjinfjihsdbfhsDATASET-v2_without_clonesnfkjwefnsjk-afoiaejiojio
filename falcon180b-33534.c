//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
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
            printf("%c", board[i][j] + '0');
        }
        printf("\n");
    }
}

void next_generation(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = 0;
            if (i > 0 && board[i - 1][j]) {
                alive_neighbors++;
            }
            if (i < HEIGHT - 1 && board[i + 1][j]) {
                alive_neighbors++;
            }
            if (j > 0 && board[i][j - 1]) {
                alive_neighbors++;
            }
            if (j < WIDTH - 1 && board[i][j + 1]) {
                alive_neighbors++;
            }
            if (alive_neighbors == 3) {
                new_board[i][j] = 1;
            } else if (alive_neighbors == 2 && board[i][j]) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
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