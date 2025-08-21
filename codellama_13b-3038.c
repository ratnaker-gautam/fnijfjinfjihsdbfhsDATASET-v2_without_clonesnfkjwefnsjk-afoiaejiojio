//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int board[WIDTH][HEIGHT];

void init_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void update_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int alive = board[i][j];
            int neighbors = 0;
            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    if (x != 0 || y != 0) {
                        neighbors += board[(i + x + WIDTH) % WIDTH][(j + y + HEIGHT) % HEIGHT];
                    }
                }
            }
            if (alive) {
                board[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                board[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    print_board();
    for (int i = 0; i < 10; i++) {
        update_board();
        print_board();
    }
    return 0;
}