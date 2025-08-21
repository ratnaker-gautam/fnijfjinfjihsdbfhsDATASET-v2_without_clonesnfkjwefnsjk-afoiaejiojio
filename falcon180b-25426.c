//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POPULATION 50

int board[ROWS][COLS];
int next_board[ROWS][COLS];
int count;

void init_board() {
    count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = 0;
            if (i > 0 && board[i-1][j] == 1) {
                alive_neighbors++;
            }
            if (j > 0 && board[i][j-1] == 1) {
                alive_neighbors++;
            }
            if (i < ROWS-1 && board[i+1][j] == 1) {
                alive_neighbors++;
            }
            if (j < COLS-1 && board[i][j+1] == 1) {
                alive_neighbors++;
            }
            if (alive_neighbors == 3 && board[i][j] == 0) {
                next_board[i][j] = 1;
            } else if (alive_neighbors!= 2 && alive_neighbors!= 3 && board[i][j] == 1) {
                next_board[i][j] = 0;
            } else {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

void game_of_life() {
    srand(time(NULL));
    init_board();
    for (int i = 0; i < POPULATION; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        board[x][y] = 1;
    }
    while (1) {
        print_board();
        next_generation();
        system("clear");
        usleep(100000);
    }
}

int main() {
    game_of_life();
    return 0;
}