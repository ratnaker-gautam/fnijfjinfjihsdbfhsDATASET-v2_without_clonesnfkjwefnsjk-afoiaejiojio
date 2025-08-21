//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define BOARD_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

typedef struct {
    int alive;
    Point position;
} Cell;

Cell board[BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].alive = 0;
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[(i * WIDTH) + j].alive) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        int alive_neighbors = 0;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if ((j == 0 && k == 0) || (j == 0 && k == 1) || (j == 0 && k == -1) || (j == 1 && k == 0) || (j == -1 && k == 0)) {
                    int neighbor_index = ((i + j * WIDTH) % BOARD_SIZE) + ((i + k * HEIGHT) / WIDTH) * WIDTH;
                    if (neighbor_index >= 0 && neighbor_index < BOARD_SIZE && board[neighbor_index].alive) {
                        alive_neighbors++;
                    }
                }
            }
        }
        if (board[i].alive && alive_neighbors < 2) {
            board[i].alive = 0;
        } else if (!board[i].alive && alive_neighbors == 3) {
            board[i].alive = 1;
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            board[i * WIDTH + j].alive = rand() % 2;
        }
    }
    while (1) {
        print_board();
        update_board();
    }
    return 0;
}