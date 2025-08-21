//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define DIM 50

char world[DIM][DIM], next[DIM][DIM];

void init() {
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            world[i][j] = rand() % 2;
        }
    }
}

void print() {
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            printf("%c", world[i][j] ? 'X' : '.');
        }
        printf("\n");
    }
    printf("\n");
}

void evolve() {
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            int count = 0;
            for (int ii = i - 1; ii <= i + 1; ii++) {
                for (int jj = j - 1; jj <= j + 1; jj++) {
                    if (ii >= 0 && ii < DIM && jj >= 0 && jj < DIM && (ii != i || jj != j) && world[ii][jj]) {
                        count++;
                    }
                }
            }
            if (world[i][j]) {
                next[i][j] = count == 2 || count == 3;
            } else {
                next[i][j] = count == 3;
            }
        }
    }
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            world[i][j] = next[i][j];
        }
    }
}

int main() {
    init();
    while (true) {
        print();
        evolve();
        usleep(100000);
    }
    return 0;
}