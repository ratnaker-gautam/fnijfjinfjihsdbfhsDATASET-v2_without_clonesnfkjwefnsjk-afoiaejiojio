//Falcon-180B DATASET v1.0 Category: Educational ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define BOARD_SIZE (WIDTH * HEIGHT)

int board[BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = 0;
    }
}

void print_board() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int index = y * WIDTH + x;
            printf("%d ", board[index]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y, int value) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                if (board[ny * WIDTH + nx] == value) {
                    ++count;
                }
            }
        }
    }
    return count;
}

void next_generation() {
    int new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; ++i) {
        int neighbors = count_neighbors(i % WIDTH, i / WIDTH, board[i]);
        if (neighbors == 3) {
            new_board[i] = 1;
        } else if (neighbors == 2) {
            new_board[i] = board[i];
        } else {
            new_board[i] = 0;
        }
    }
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = new_board[i];
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int start_x = rand() % WIDTH, start_y = rand() % HEIGHT;
    board[start_y * WIDTH + start_x] = 1;
    int num_iterations = 0;
    while (num_iterations < 100) {
        print_board();
        next_generation();
        ++num_iterations;
        usleep(100000);
    }
    return 0;
}