//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define ALIVE 1
#define DEAD 0

int board[HEIGHT][WIDTH];

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = DEAD;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == ALIVE) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i + j!= 0 && board[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH] == ALIVE) ||
                (i!= 0 && board[(y + i - 1 + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH] == ALIVE) ||
                (j!= 0 && board[(y + i + HEIGHT) % HEIGHT][(x + j - 1 + WIDTH) % WIDTH] == ALIVE) ||
                (i + j!= 0 && board[(y + i - 1 + HEIGHT) % HEIGHT][(x + j - 1 + WIDTH) % WIDTH] == ALIVE)) {
                count++;
            }
        }
    }
    if (board[y][x] == ALIVE && count < 2) {
        board[y][x] = DEAD;
    } else if (board[y][x] == DEAD && count == 3) {
        board[y][x] = ALIVE;
    }
}

void game_of_life() {
    init_board();
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 1) {
                board[i][j] = ALIVE;
            }
        }
    }
    int alive_cells = 0;
    while (alive_cells > 0) {
        print_board();
        alive_cells = 0;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                count_neighbors(i, j);
            }
        }
        alive_cells = 0;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (board[i][j] == ALIVE) {
                    alive_cells++;
                }
            }
        }
    }
}

int main() {
    game_of_life();
    return 0;
}