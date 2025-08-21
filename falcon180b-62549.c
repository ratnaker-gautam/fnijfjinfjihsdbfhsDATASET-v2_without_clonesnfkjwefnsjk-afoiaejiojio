//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int numDrops;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    numDrops = 0;
}

void addDrop() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    if (grid[y][x] == 0) {
        grid[y][x] = 1;
        numDrops++;
    }
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int checkNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[y][x-1] == 1) count++;
    if (x < WIDTH-1 && grid[y][x+1] == 1) count++;
    if (y > 0 && grid[y-1][x] == 1) count++;
    if (y < HEIGHT-1 && grid[y+1][x] == 1) count++;
    return count;
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                int neighbors = checkNeighbors(j, i);
                if (neighbors == THRESHOLD) {
                    grid[i][j] = 2;
                } else if (neighbors > 0) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    for (int i = 0; i < DROPS; i++) {
        addDrop();
    }
    display();
    percolate();
    display();
    printf("Number of drops: %d\n", numDrops);
    return 0;
}