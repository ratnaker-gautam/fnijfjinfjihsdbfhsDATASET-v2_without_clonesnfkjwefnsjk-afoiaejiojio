//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 50
#define WIDTH 100
#define BOARD_SIZE HEIGHT * WIDTH

#define EMPTY 0
#define ALIVE 1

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
            if (board[i * WIDTH + j] == ALIVE) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i) % HEIGHT;
            int ny = (y + j) % WIDTH;
            if (board[(nx * WIDTH) + ny] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    int new_board[BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        int x = i % HEIGHT;
        int y = i / HEIGHT;
        int neighbors = count_neighbors(x, y);

        if (board[i] == ALIVE) {
            if (neighbors == 2 || neighbors == 3) {
                new_board[i] = ALIVE;
            } else {
                new_board[i] = EMPTY;
            }
        } else {
            if (neighbors == 3) {
                new_board[i] = ALIVE;
            } else {
                new_board[i] = EMPTY;
            }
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
        printf("Generation: %d\n", generation);
        next_generation();
        generation++;
        sleep(1);
    }

    return 0;
}