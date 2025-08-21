//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int board[SIZE][SIZE];

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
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
    if (board[x - 1][y - 1]) count++;
    if (board[x][y - 1]) count++;
    if (board[x + 1][y - 1]) count++;
    if (board[x - 1][y]) count++;
    if (board[x][y]) count++;
    if (board[x + 1][y]) count++;
    if (board[x - 1][y + 1]) count++;
    if (board[x][y + 1]) count++;
    if (board[x + 1][y + 1]) count++;
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1) {
                if (neighbors < 2) {
                    board[i][j] = 0;
                } else if (neighbors > 3) {
                    board[i][j] = 0;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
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
        print_board();
        printf("\nGeneration: %d", generation);
        next_generation();
        generation++;
        usleep(100000);
    }
    return 0;
}