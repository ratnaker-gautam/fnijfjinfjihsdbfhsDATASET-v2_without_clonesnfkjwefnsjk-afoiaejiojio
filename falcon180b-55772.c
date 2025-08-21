//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define BOARD_SIZE (HEIGHT * WIDTH)

#define ALIVE 1
#define DEAD 0

int board[BOARD_SIZE];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[(i * WIDTH) + j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        int alive_neighbors = 0;
        if (i > 0 && board[(i - 1) / WIDTH] == ALIVE) {
            alive_neighbors++;
        }
        if (i < BOARD_SIZE - WIDTH && board[(i + 1) / WIDTH] == ALIVE) {
            alive_neighbors++;
        }
        if (i % WIDTH > 0 && board[i - 1] == ALIVE) {
            alive_neighbors++;
        }
        if (i % WIDTH < WIDTH - 1 && board[i + 1] == ALIVE) {
            alive_neighbors++;
        }
        if (alive_neighbors == 3 || alive_neighbors == 2 && board[i] == ALIVE) {
            new_board[i] = ALIVE;
        } else {
            new_board[i] = DEAD;
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        printf("Generation %d\n", generation);
        next_generation();
        generation++;
        usleep(100000); // Sleep for 100ms between generations
    }
    return 0;
}