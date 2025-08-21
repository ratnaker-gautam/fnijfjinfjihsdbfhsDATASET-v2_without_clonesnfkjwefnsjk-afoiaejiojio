//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 100
#define NEIGHBOR_COUNT 8
#define DEAD_CELL 0
#define LIVE_CELL 1
#define BOARD_WIDTH 20
#define BOARD_HEIGHT 10

int board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    int x, y;
    srand(time(NULL));
    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            board[x][y] = rand() % 2;
        }
    }
}

void print_board() {
    int x, y;
    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            if (board[x][y] == LIVE_CELL) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    int neighbors[NEIGHBOR_COUNT];
    int i;
    for (i = 0; i < NEIGHBOR_COUNT; i++) {
        int nx = x - 1 + i % 3;
        int ny = y - 1 + i / 3;
        if (nx >= 0 && nx < BOARD_WIDTH && ny >= 0 && ny < BOARD_HEIGHT) {
            neighbors[i] = board[nx][ny];
            count += neighbors[i];
        } else {
            neighbors[i] = 0;
        }
    }
    return count;
}

void next_generation() {
    int x, y;
    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            int count = count_neighbors(x, y);
            if (board[x][y] == LIVE_CELL) {
                if (count < 2) {
                    board[x][y] = DEAD_CELL;
                } else if (count > 3) {
                    board[x][y] = DEAD_CELL;
                }
            } else {
                if (count == 3) {
                    board[x][y] = LIVE_CELL;
                }
            }
        }
    }
}

int main() {
    init_board();
    while (1) {
        print_board();
        system("clear");
        next_generation();
        usleep(100000);
    }
    return 0;
}