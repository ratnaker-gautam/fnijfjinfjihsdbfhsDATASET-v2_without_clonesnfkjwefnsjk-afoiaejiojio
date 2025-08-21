//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBOR_COUNT 9
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && ny >= 0 && nx < ROWS && ny < COLS) {
                count += board[nx][ny];
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    board[i][j] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = ALIVE;
                }
            }
        }
    }
}

int main() {
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        printf("Generation %d\n", generation);
        next_generation();
        generation++;
        usleep(100000); // 1/10 second delay
    }
    return 0;
}