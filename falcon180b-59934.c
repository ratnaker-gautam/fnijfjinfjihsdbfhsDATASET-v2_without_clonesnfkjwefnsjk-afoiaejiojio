//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH]; // the grid of squares
int drops; // the number of drops
int threshold; // the number of neighbors a square must have to be considered "full"

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // initialize the grid randomly
        }
    }
    drops = 0;
    threshold = THRESHOLD;
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y]) count++;
    if (x < WIDTH-1 && grid[x+1][y]) count++;
    if (y > 0 && grid[x][y-1]) count++;
    if (y < HEIGHT-1 && grid[x][y+1]) count++;
    if (x > 0 && y > 0 && grid[x-1][y-1]) count++;
    if (x < WIDTH-1 && y > 0 && grid[x+1][y-1]) count++;
    if (x > 0 && y < HEIGHT-1 && grid[x-1][y+1]) count++;
    if (x < WIDTH-1 && y < HEIGHT-1 && grid[x+1][y+1]) count++;
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (!grid[x][y]) {
            grid[x][y] = 1;
            drops++;
        }
    }
}

int main() {
    init();
    printf("Initial grid:\n");
    display();
    percolate();
    printf("Final grid:\n");
    display();
    printf("Number of drops: %d\n", drops);
    return 0;
}