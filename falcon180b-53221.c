//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define NEIGHBORS 8

int universe[ROWS][COLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            universe[i][j] = rand() % 2;
        }
    }
}

void print() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", universe[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i == -1 && j == -1) || (i == 1 && j == 1))
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                count += universe[nx][ny];
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = count_neighbors(i, j);
            if (universe[i][j] == 1 && count < 2) {
                universe[i][j] = 0;
            } else if (universe[i][j] == 0 && count == 3) {
                universe[i][j] = 1;
            }
        }
    }
}

int main() {
    init();
    int iterations = 0;
    while (iterations < 10000) {
        print();
        next_generation();
        iterations++;
        usleep(100000);
    }
    return 0;
}