//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 0.5

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (x < WIDTH - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y < HEIGHT - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    grid[x][y] = 1;
    count++;
}

int main() {
    init();
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 0 && rand() % 100 < THRESHOLD) {
            percolate(x, y);
        }
    }
    display();
    printf("Total drops: %d\n", DROPS);
    printf("Total percolated: %d\n", count);
    return 0;
}