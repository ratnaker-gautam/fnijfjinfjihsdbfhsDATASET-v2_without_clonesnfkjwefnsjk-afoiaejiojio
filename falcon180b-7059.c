//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 100
#define ROWS 6
#define COLS 10

int grid[ROWS][COLS] = {0};
int drops = 0;
int percolated = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void display() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (grid[x][y] == 1) {
            grid[x][y] = 0;
            percolated = 1;
        } else {
            grid[x][y] = 1;
        }
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        percolate();
        display();
    }
    if (percolated == 1) {
        printf("Percolation Occurred!\n");
    } else {
        printf("No Percolation Occurred.\n");
    }
    return 0;
}