//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 80
#define POPULATION 50

int board[ROWS][COLS];
int next_board[ROWS][COLS];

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
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("  ");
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
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;
            if (board[nx][ny] == 1) {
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
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                next_board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                next_board[i][j] = 1;
            } else {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

int main() {
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        next_generation();
        generation++;
        if (generation % 10 == 0) {
            printf("Generation: %d\n", generation);
        }
        system("clear");
    }
    return 0;
}