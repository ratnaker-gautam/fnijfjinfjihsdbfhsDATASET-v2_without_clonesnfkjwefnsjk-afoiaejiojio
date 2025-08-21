//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30

int grid[HEIGHT][WIDTH];
int top = 0;
int bottom = HEIGHT - 1;
int left = 0;
int right = WIDTH - 1;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void rand_fill() {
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
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (grid[x - 1][y] == 1) {
        count++;
    }
    if (grid[x + 1][y] == 1) {
        count++;
    }
    if (grid[x][y - 1] == 1) {
        count++;
    }
    if (grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    while (top < bottom) {
        for (int i = left; i < right; i++) {
            if (grid[top][i] == 1) {
                grid[top][i] = 0;
                grid[bottom][i] = 1;
                top++;
                bottom--;
            }
        }
        top++;
        bottom--;
    }
}

int main() {
    init();
    rand_fill();
    display();
    percolate();
    display();
    return 0;
}