//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define BOARD_SIZE (WIDTH * HEIGHT)
#define ALIVE 1
#define DEAD 0

int board[BOARD_SIZE];
int next_board[BOARD_SIZE];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i * WIDTH + j]? '#' : '.');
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
            count += board[(y + i) * WIDTH + x + j];
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        next_board[i] = 0;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        int n = count_neighbors(i % WIDTH, i / WIDTH);
        if (board[i] == ALIVE && (n < 2 || n > 3)) {
            next_board[i] = DEAD;
        } else if (board[i] == DEAD && n == 3) {
            next_board[i] = ALIVE;
        }
    }
}

int main() {
    init_board();
    while (1) {
        print_board();
        next_generation();
        for (int i = 0; i < BOARD_SIZE; i++) {
            board[i] = next_board[i];
        }
        usleep(100000);
    }
    return 0;
}