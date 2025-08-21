//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define BOARD_SIZE (WIDTH * HEIGHT)
#define NEIGHBOURS_OFFSET -1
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
            printf("%c", board[i * WIDTH + j] == ALIVE? '#' : '.');
        }
        printf("\n");
    }
}

void count_neighbours(int x, int y, int count[9]) {
    int neighbours = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int index = (y + i + HEIGHT) % HEIGHT * WIDTH + x + j + WIDTH;
            if (index >= 0 && index < BOARD_SIZE && board[index] == ALIVE) {
                count[neighbours++] = index;
            }
        }
    }
}

void next_generation() {
    int new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        if (board[i] == ALIVE) {
            count_neighbours(i % WIDTH, i / WIDTH, &count);
        }
        new_board[i] = count == 2 || count == 3? ALIVE : EMPTY;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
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