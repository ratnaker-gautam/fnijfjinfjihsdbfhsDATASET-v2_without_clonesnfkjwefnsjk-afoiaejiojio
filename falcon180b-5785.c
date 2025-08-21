//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define ALIVE 1
#define DEAD 0

int board[HEIGHT][WIDTH];
int next_board[HEIGHT][WIDTH];

void init() {
    int x, y;
    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            board[y][x] = rand() % 2;
        }
    }
}

void print_board() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (board[y][x] == ALIVE) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT)) {
                if (board[y + j][x + i] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void next_generation() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(x, y);
            if (board[y][x] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    next_board[y][x] = DEAD;
                } else {
                    next_board[y][x] = ALIVE;
                }
            } else {
                if (neighbors == 3) {
                    next_board[y][x] = ALIVE;
                } else {
                    next_board[y][x] = DEAD;
                }
            }
        }
    }
}

void game_of_life() {
    init();
    while (1) {
        print_board();
        next_generation();
        system("clear");
    }
}

int main() {
    srand(time(NULL));
    game_of_life();
    return 0;
}