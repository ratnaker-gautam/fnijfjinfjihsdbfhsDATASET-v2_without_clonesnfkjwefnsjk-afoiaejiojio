//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int grid[SIZE][SIZE];
int top[SIZE][SIZE];
int bottom[SIZE][SIZE];

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
            top[i][j] = -1;
            bottom[i][j] = -1;
        }
    }
}

void add_water() {
    int i, j;
    srand(time(NULL));
    i = rand() % SIZE;
    j = rand() % SIZE;
    if (grid[i][j] == 0 && top[i][j] == -1) {
        grid[i][j] = 1;
        top[i][j] = 0;
    }
}

void percolate() {
    int i, j, k, l;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                k = i;
                l = j;
                while (k < SIZE && grid[k][j] == 1) {
                    k++;
                }
                while (l < SIZE && grid[i][l] == 1) {
                    l++;
                }
                if (top[i][j] == -1) {
                    top[i][j] = k - 1;
                }
                if (bottom[i][j] == -1) {
                    bottom[i][j] = l - 1;
                }
            }
        }
    }
}

void draw() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    int i;
    for (i = 0; i < 1000; i++) {
        add_water();
        percolate();
        draw();
        printf("\nPress enter to continue...");
        getchar();
    }
    return 0;
}