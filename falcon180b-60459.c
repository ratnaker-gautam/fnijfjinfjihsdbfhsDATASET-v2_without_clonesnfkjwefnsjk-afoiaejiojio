//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define BOARD_SIZE (WIDTH * HEIGHT)
#define ALIVE_CELL 1
#define DEAD_CELL 0
#define NEIGHBOR_COUNT 8

int board[BOARD_SIZE];

void init_board(void) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = rand() % 2;
    }
}

void print_board(void) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%d ", board[y * WIDTH + x]);
        }
        printf("\n");
    }
}

int count_alive_neighbors(int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            int nx = (x + dx + WIDTH) % WIDTH;
            int ny = (y + dy + HEIGHT) % HEIGHT;
            count += board[(ny * WIDTH + nx) / BOARD_SIZE];
        }
    }
    return count;
}

void next_generation(void) {
    int new_board[BOARD_SIZE];
    memset(new_board, 0, sizeof(new_board));

    for (int i = 0; i < BOARD_SIZE; ++i) {
        int alive_neighbors = count_alive_neighbors(i % WIDTH, i / WIDTH);
        if (board[i] == ALIVE_CELL) {
            new_board[i] = (alive_neighbors < 2 || alive_neighbors > 3)? DEAD_CELL : ALIVE_CELL;
        } else {
            new_board[i] = (alive_neighbors == 3)? ALIVE_CELL : DEAD_CELL;
        }
    }

    memcpy(board, new_board, sizeof(board));
}

int main(void) {
    init_board();
    print_board();

    while (1) {
        next_generation();
        print_board();
        usleep(100000);
    }

    return 0;
}