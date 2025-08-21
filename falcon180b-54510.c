//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_ITER 1000

int grid[MAX_SIZE][MAX_SIZE];
int size;

void init(int s) {
    size = s;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 0) {
                    grid[i - 1][j] = 1;
                }
                if (i < size - 1 && grid[i + 1][j] == 0) {
                    grid[i + 1][j] = 1;
                }
                if (j > 0 && grid[i][j - 1] == 0) {
                    grid[i][j - 1] = 1;
                }
                if (j < size - 1 && grid[i][j + 1] == 0) {
                    grid[i][j + 1] = 1;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int count_filled() {
    int count = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    int s = rand() % 50 + 10;
    init(s);
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
            }
        }
    }
    for (int i = 0; i < MAX_ITER; i++) {
        percolate();
    }
    printf("Iteration %d:\n", MAX_ITER);
    print_grid();
    printf("Filled: %d\n", count_filled());
    return 0;
}