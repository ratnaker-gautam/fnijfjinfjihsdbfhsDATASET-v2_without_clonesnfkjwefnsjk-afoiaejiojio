//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define NUM_CELLS (WIDTH * HEIGHT)

#define DEAD 0
#define ALIVE 1

int board[NUM_CELLS];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = rand() % 2;
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i * WIDTH + j] == ALIVE) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if (board[(ny * WIDTH) + nx] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    int new_board[NUM_CELLS];
    for (int i = 0; i < NUM_CELLS; i++) {
        int x = i % WIDTH;
        int y = i / WIDTH;
        int neighbors = count_neighbors(x, y);
        if (board[i] == ALIVE) {
            if (neighbors < 2 || neighbors > 3) {
                new_board[i] = DEAD;
            } else {
                new_board[i] = ALIVE;
            }
        } else {
            if (neighbors == 3) {
                new_board[i] = ALIVE;
            } else {
                new_board[i] = DEAD;
            }
        }
    }
    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    init_board();
    while (1) {
        print_board();
        next_generation();
        usleep(100000);
    }
    return 0;
}