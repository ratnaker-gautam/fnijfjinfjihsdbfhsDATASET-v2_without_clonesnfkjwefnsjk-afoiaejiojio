//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define BOARD_SIZE (WIDTH * HEIGHT)
#define TRUE 1
#define FALSE 0

typedef struct {
    int x, y;
} cell_t;

void init_board(int board[BOARD_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void print_board(int board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == 1) {
            printf("\033[42m");
        } else {
            printf("\033[47m");
        }
        printf("  ");
        if (board[i] == 1) {
            printf("\033[0m\033[41mX\033[0m");
        } else {
            printf("\033[0m\033[47m.\033[0m");
        }
    }
}

void next_generation(int board[BOARD_SIZE]) {
    int new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        int alive_neighbours = 0;
        int x = i % WIDTH;
        int y = i / WIDTH;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                int neighbour_index = (x + j + WIDTH) % WIDTH * HEIGHT + (y + k + HEIGHT) % HEIGHT;
                if (j == 0 && k == 0) {
                    continue;
                }
                alive_neighbours += board[neighbour_index];
            }
        }
        if (board[i] == 1 && (alive_neighbours < 2 || alive_neighbours > 3)) {
            new_board[i] = 0;
        } else if (board[i] == 0 && alive_neighbours == 3) {
            new_board[i] = 1;
        } else {
            new_board[i] = board[i];
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    int board[BOARD_SIZE];
    init_board(board);
    while (1) {
        print_board(board);
        printf("\n");
        next_generation(board);
        usleep(200000);
    }
    return 0;
}