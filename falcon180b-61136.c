//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: energetic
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
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int check(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return 0;
    }
    return 1;
}

void percolate(int x, int y) {
    if (grid[x][y] == 1) {
        grid[x][y] = 0;
        count++;
    }
}

void drop() {
    int x = rand() % HEIGHT;
    int y = rand() % WIDTH;
    if (grid[x][y] == 1) {
        grid[x][y] = 0;
        count++;
    }
}

int main() {
    init();
    int x, y;
    while (count < DROPS) {
        display();
        printf("Enter coordinates (x y): ");
        scanf("%d %d", &x, &y);
        if (check(x, y)) {
            drop();
        }
    }
    display();
    printf("Percolation occurred after %d drops.\n", count);
    return 0;
}