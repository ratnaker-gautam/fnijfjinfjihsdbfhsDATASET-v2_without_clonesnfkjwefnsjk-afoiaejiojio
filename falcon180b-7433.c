//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_TRIALS 100

int grid[MAX_SIZE][MAX_SIZE] = {0};
int top[MAX_SIZE] = {0};
int bottom[MAX_SIZE] = {0};
int left[MAX_SIZE] = {0};
int right[MAX_SIZE] = {0};
int num_sites = 0;

void initialize() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1) {
                num_sites++;
            }
        }
    }
    for (i = 0; i < MAX_SIZE; i++) {
        top[i] = i - 1;
        if (top[i] < 0) {
            top[i] = MAX_SIZE - 1;
        }
        bottom[i] = i + 1;
        if (bottom[i] >= MAX_SIZE) {
            bottom[i] = 0;
        }
        left[i] = i - 1;
        if (left[i] < 0) {
            left[i] = MAX_SIZE - 1;
        }
        right[i] = i + 1;
        if (right[i] >= MAX_SIZE) {
            right[i] = 0;
        }
    }
}

void percolate() {
    int i, j, k, l;
    for (k = 0; k < MAX_TRIALS; k++) {
        i = rand() % MAX_SIZE;
        j = rand() % MAX_SIZE;
        if (grid[i][j] == 1) {
            grid[i][j] = 2;
            if (top[i]!= -1 && grid[top[i]][j] == 1) {
                grid[top[i]][j] = 2;
            }
            if (bottom[i]!= -1 && grid[bottom[i]][j] == 1) {
                grid[bottom[i]][j] = 2;
            }
            if (left[i]!= -1 && grid[i][left[i]] == 1) {
                grid[i][left[i]] = 2;
            }
            if (right[i]!= -1 && grid[i][right[i]] == 1) {
                grid[i][right[i]] = 2;
            }
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (grid[i][j] == 0) {
                printf(".");
            } else if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf("Y");
            }
        }
        printf("\n");
    }
}

int main() {
    int i, j;
    initialize();
    percolate();
    printf("Before Percolation:\n");
    print_grid();
    printf("\nAfter Percolation:\n");
    print_grid();
    printf("\nNumber of Sites: %d\n", num_sites);
    return 0;
}