//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: puzzling
// Game of Life puzzle
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int board[HEIGHT][WIDTH];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (board[(i + k + HEIGHT) % HEIGHT][(j + l + WIDTH) % WIDTH] == 1) {
                        alive_neighbors++;
                    }
                }
            }
            if (alive_neighbors == 3 || (alive_neighbors == 2 && board[i][j] == 1)) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }
    memcpy(board, new_board, sizeof(board));
}

int main() {
    init_board();
    print_board();
    for (int i = 0; i < 10; i++) {
        next_generation();
        print_board();
    }
    return 0;
}