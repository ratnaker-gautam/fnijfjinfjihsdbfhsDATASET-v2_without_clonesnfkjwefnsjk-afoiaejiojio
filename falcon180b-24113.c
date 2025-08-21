//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 0.5

int grid[ROWS][COLS] = {0};
int drops = 0;
double porosity = 1.0;
double threshold = THRESHOLD;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            drops++;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    init_grid();
    percolate();
    printf("Percolation with %d drops:\n", drops);
    print_grid();
    printf("Porosity: %.2f\n", porosity);
    printf("Threshold: %.2f\n", threshold);
    return 0;
}