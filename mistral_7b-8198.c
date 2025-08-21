//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 100

typedef struct {
    int x, y;
} point;

bool grid[N][N];
point puddles[N * N];
int num_puddles = 0;

void print_grid() {
    int i, j;

    printf("\n");
    for(i = 0; i < N; i++) {
        for(j = 0; j < N; j++) {
            if(i == 0) printf("| %2d ", j);
            if(grid[i][j]) printf("X ");
            else if(num_puddles && j == puddles[num_puddles-1].x && i == puddles[num_puddles-1].y)
                printf("O ");
            else printf("._ ");
        }
        printf("|\n");
    }
}

bool random_point() {
    point p;
    int x, y;

    do {
        x = rand() % N;
        y = rand() % N;
    } while (grid[x][y]);

    p.x = x;
    p.y = y;
    puddles[num_puddles++] = p;

    grid[x][y] = true;

    return true;
}

bool percolates(int x, int y) {
    if(x < 0 || x >= N || y < 0 || y >= N) return false;

    if(grid[x][y]) return true;

    grid[x][y] = true;

    if(percolates(x+1, y)) return true;
    if(percolates(x-1, y)) return true;
    if(percolates(x, y+1)) return true;
    if(percolates(x, y-1)) return true;

    grid[x][y] = false;

    return false;
}

int main() {
    srand(time(NULL));
    int i;

    for(i = 0; i < N * N; i++) grid[i / N][i % N] = false;

    printf("Percolation Simulation\n");
    printf("----------------------\n");

    while(num_puddles < 2) random_point();

    print_grid();

    if(percolates(0, 0)) printf("\nPercolation occurs!\n");
    else printf("\nNo percolation.\n");

    return 0;
}