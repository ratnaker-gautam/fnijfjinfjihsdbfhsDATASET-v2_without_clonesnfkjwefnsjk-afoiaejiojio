//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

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
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, nx, ny, count = 0;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 1) {
            count++;
            grid[x][y] = 0;
            nx = x;
            ny = y;
            while (nx < HEIGHT && grid[nx][y] == 1) {
                grid[nx][y] = 0;
                nx++;
            }
            nx--;
            ny = (y + 1) % WIDTH;
            while (ny < WIDTH && grid[x][ny] == 1) {
                grid[x][ny] = 0;
                ny++;
            }
            ny--;
            if (nx > 0 && grid[nx - 1][y] == 1) {
                grid[nx - 1][y] = 0;
            }
            if (ny > 0 && grid[x][ny - 1] == 1) {
                grid[x][ny - 1] = 0;
            }
        }
    }
    printf("Percolation threshold: %d drops\n", THRESHOLD);
    printf("Total drops: %d\n", DROPS);
    printf("Percolating drops: %d\n", count);
}

int main() {
    init();
    display();
    percolate();
    display();
    return 0;
}