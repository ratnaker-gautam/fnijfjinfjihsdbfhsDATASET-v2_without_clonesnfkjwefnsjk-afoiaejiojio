//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define BOARD_SIZE (HEIGHT * WIDTH)

void init_board(char board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = rand() % 2;
    }
}

void print_board(const char board[BOARD_SIZE]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%c", board[y * WIDTH + x]? '#' : '.');
        }
        printf("\n");
    }
}

int count_neighbors(const char board[BOARD_SIZE], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0)
                continue;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += board[(ny * WIDTH + nx) / BOARD_SIZE];
            }
        }
    }
    return count;
}

void next_generation(char board[BOARD_SIZE]) {
    char new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; ++i) {
        int x = i % WIDTH;
        int y = i / WIDTH;
        int neighbors = count_neighbors(board, x, y);
        if (neighbors == 3 || (neighbors == 2 && board[i])) {
            new_board[i] = 1;
        } else {
            new_board[i] = 0;
        }
    }
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = new_board[i];
    }
}

int main(void) {
    srand(time(NULL));
    char board[BOARD_SIZE];
    init_board(board);

    while (1) {
        print_board(board);
        next_generation(board);
        usleep(100000);
    }

    return 0;
}