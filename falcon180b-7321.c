//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000
#define POROSITY 0.6
#define ROWS 20
#define COLS 30
#define BORDERS 2

int grid[ROWS][COLS];
int drops[DROPS];

void init_grid() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void init_drops() {
    srand(time(NULL));
    for(int i = 0; i < DROPS; i++) {
        drops[i] = rand() % ROWS;
    }
}

void print_grid() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate_drops() {
    for(int i = 0; i < DROPS; i++) {
        int r = drops[i];
        int c = rand() % COLS;
        int count = 0;

        while(grid[r][c] == 0) {
            count++;
            if(count == 5) {
                break;
            }
            r = (r + 1) % ROWS;
            c = (c + 1) % COLS;
        }

        if(count == 5) {
            grid[r][c] = 1;
        }
    }
}

int main() {
    init_grid();
    init_drops();

    for(int i = 0; i < DROPS; i++) {
        percolate_drops();
    }

    print_grid();

    return 0;
}