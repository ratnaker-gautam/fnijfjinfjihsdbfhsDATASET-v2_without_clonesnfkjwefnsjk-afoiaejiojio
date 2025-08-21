//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];
int count_neighbors(int x, int y);

void init_board() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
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
    if (x > 0 && board[x-1][y] == ALIVE) {
        count++;
    }
    if (x < ROWS-1 && board[x+1][y] == ALIVE) {
        count++;
    }
    if (y > 0 && board[x][y-1] == ALIVE) {
        count++;
    }
    if (y < COLS-1 && board[x][y+1] == ALIVE) {
        count++;
    }
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && neighbors == 3) {
                board[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    int gen = 0;
    init_board();
    while (1) {
        print_board();
        printf("Generation %d\n", gen);
        next_generation();
        gen++;
        usleep(100000);
    }
    return 0;
}