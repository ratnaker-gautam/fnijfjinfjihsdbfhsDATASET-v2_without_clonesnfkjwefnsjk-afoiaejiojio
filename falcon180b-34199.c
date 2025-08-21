//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define DROPS 100

int grid[SIZE][SIZE];
int num_drops = 0;
int num_sites = 0;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            num_drops++;
            if (check_percolation()) {
                printf("Percolation occurred after %d drops.\n", num_drops);
                exit(0);
            }
        }
    }
}

int check_percolation() {
    int x, y;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                if (i == 0 || grid[i-1][j] == 1) {
                    num_sites++;
                }
                if (i == SIZE-1 || grid[i+1][j] == 1) {
                    num_sites++;
                }
                if (j == 0 || grid[i][j-1] == 1) {
                    num_sites++;
                }
                if (j == SIZE-1 || grid[i][j+1] == 1) {
                    num_sites++;
                }
            }
        }
    }
    return num_sites == SIZE*SIZE - 1;
}

int main() {
    init_grid();
    print_grid();
    percolate();
    return 0;
}