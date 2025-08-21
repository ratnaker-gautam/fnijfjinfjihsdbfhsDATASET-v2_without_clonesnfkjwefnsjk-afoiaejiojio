//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define BOARD_WIDTH 80
#define BOARD_HEIGHT 20

int board[BOARD_SIZE][BOARD_HEIGHT];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            printf("%c", board[i][j]? '*' : '.');
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            count += board[(x + i + BOARD_SIZE) % BOARD_SIZE][(y + j + BOARD_HEIGHT) % BOARD_HEIGHT];
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1) {
                if (neighbors < 2)
                    board[i][j] = 0;
                else if (neighbors > 3)
                    board[i][j] = 0;
            } else {
                if (neighbors == 3)
                    board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int generation = 0;
    while (1) {
        system("clear");
        printf("Generation %d\n", generation);
        print_board();
        next_generation();
        generation++;
        usleep(100000);
    }
    return 0;
}