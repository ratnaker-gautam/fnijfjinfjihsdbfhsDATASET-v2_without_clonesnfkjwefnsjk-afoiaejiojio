//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50
#define STEPS 100
#define NEIGHBOURS 8
#define BIRTH_THRESHOLD 3
#define SURVIVAL_THRESHOLD 2

int board[ROWS][COLS];

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void randomize_board() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

int count_neighbours(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS]) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbours = count_neighbours(i, j);
            if (board[i][j] == 1 && neighbours < BIRTH_THRESHOLD) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbours >= BIRTH_THRESHOLD) {
                board[i][j] = 1;
            } else if (board[i][j] == 1 && neighbours >= SURVIVAL_THRESHOLD) {
                board[i][j] = 1;
            } else {
                board[i][j] = 0;
            }
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int i;
    init_board();
    randomize_board();
    for (i = 0; i < STEPS; i++) {
        next_generation();
        print_board();
        usleep(100000);
    }
    return 0;
}