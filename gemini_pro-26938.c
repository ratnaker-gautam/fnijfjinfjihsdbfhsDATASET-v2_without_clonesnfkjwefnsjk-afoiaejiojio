//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 100
#define HEIGHT 100

int grid[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];
int n_open_sites;
int n_visited;

int is_valid(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        return grid[x][y] == 0 && visited[x][y] == 0;
    }
    return 0;
}

void visit(int x, int y) {
    if (!is_valid(x, y)) {
        return;
    }
    visited[x][y] = 1;
    n_visited++;
    visit(x+1, y);
    visit(x-1, y);
    visit(x, y+1);
    visit(x, y-1);
}

int get_n_open_sites() {
    return n_open_sites;
}

int get_n_visited() {
    return n_visited;
}

void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (visited[i][j] == 1) {
                printf("X");
            } else if (grid[i][j] == 0) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (rand() % 10 == 0) {
                grid[i][j] = 1;
            }
        }
    }
    visit(rand() % WIDTH, rand() % HEIGHT);
    print_grid();
    return 0;
}