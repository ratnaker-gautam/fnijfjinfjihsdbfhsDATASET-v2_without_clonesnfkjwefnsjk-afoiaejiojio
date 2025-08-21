//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define WIDTH 10
#define HEIGHT 10
#define DROPS 1000

int grid[SIZE][SIZE];
int drops[DROPS];
int num_drops = 0;
int num_hits = 0;

void init_grid() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void init_drops() {
    srand(time(NULL));
    for(int i=0; i<DROPS; i++) {
        drops[i] = rand() % (WIDTH * HEIGHT);
    }
}

void percolate() {
    for(int i=0; i<DROPS; i++) {
        int x = drops[i] % WIDTH;
        int y = drops[i] / WIDTH;
        if(grid[y][x] == 0) {
            grid[y][x] = 1;
            num_hits++;
        }
    }
}

void print_grid() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    init_grid();
    init_drops();
    percolate();
    print_grid();
    printf("Number of hits: %d\n", num_hits);
    return 0;
}