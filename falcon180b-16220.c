//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_WIDTH 50
#define BOARD_HEIGHT 50

int board[BOARD_WIDTH][BOARD_HEIGHT];

void init_board() {
    int i, j;
    for (i = 0; i < BOARD_WIDTH; i++) {
        for (j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < BOARD_WIDTH; i++) {
        for (j = 0; j < BOARD_HEIGHT; j++) {
            if (board[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, count = 0;
    for (i = 0; i < BOARD_WIDTH; i++) {
        for (j = 0; j < BOARD_HEIGHT; j++) {
            int alive_neighbors = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                alive_neighbors++;
            }
            if (i < BOARD_WIDTH - 1 && board[i + 1][j] == 1) {
                alive_neighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                alive_neighbors++;
            }
            if (j < BOARD_HEIGHT - 1 && board[i][j + 1] == 1) {
                alive_neighbors++;
            }
            if (alive_neighbors == 3) {
                board[i][j] = 1;
            } else if (alive_neighbors < 2 || alive_neighbors > 3) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        next_generation();
        generation++;
        printf("Generation %d\n", generation);
        fflush(stdout);
        usleep(100000);
    }
    return 0;
}