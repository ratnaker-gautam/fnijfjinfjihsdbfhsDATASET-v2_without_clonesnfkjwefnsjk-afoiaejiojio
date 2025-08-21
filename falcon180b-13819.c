//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 50
#define BOARD_SIZE (WIDTH * HEIGHT)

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
            printf("%d ", board[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < HEIGHT) && (y + j >= 0 && y + j < WIDTH)) {
                count += board[x + i * WIDTH + y + j];
            }
        }
    }
    return count;
}

void next_generation() {
    int new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        int neighbors = count_neighbors(i / WIDTH, i % WIDTH);
        if (board[i] == 1) {
            new_board[i] = 1;
        } else if (neighbors == 3) {
            new_board[i] = 1;
        } else {
            new_board[i] = 0;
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
        next_generation();
        generation++;
        if (generation == 100) {
            break;
        }
    }
    return 0;
}