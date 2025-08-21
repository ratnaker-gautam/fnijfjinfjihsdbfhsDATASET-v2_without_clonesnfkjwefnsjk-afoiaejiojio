//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POPULATION 500

int board[ROWS][COLS] = {0};
int next_board[ROWS][COLS] = {0};
int count = 0;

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
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y) {
    int neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && board[nx][ny] == 1) {
                neighbors++;
            }
        }
    }
    if (neighbors < 2) {
        next_board[x][y] = 0;
    } else if (neighbors == 2 || neighbors == 3) {
        next_board[x][y] = 1;
    } else {
        next_board[x][y] = 0;
    }
}

void update_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            count_neighbors(i, j);
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

void game_of_life() {
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        printf("\nGeneration %d\n", generation);
        update_board();
        generation++;
        if (generation == 1000) {
            break;
        }
    }
}

int main() {
    game_of_life();
    return 0;
}