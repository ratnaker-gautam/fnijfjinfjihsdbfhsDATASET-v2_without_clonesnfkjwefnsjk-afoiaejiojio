//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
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
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", board[i * WIDTH + j] == DEAD? '.' : '*');
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if (i == 0 && j == 0)
                continue;
            count += board[nx * WIDTH + ny];
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < NUM_CELLS; i++) {
        int x = i % WIDTH;
        int y = i / WIDTH;
        int neighbors = count_neighbors(x, y);
        if (board[i] == DEAD && neighbors == 3) {
            board[i] = ALIVE;
        } else if (board[i] == ALIVE && (neighbors < 2 || neighbors > 3)) {
            board[i] = DEAD;
        }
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