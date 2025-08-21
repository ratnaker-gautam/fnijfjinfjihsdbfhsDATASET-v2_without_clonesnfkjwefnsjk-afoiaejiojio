//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define N 10
char grid[N][N];
int count = 0;

void printGrid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2 == 0 ? '*' : ' ';
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == '*') {
                count++;
                if (i == 0 || j == 0 || grid[i - 1][j] == '*' || grid[i][j - 1] == '*') {
                    if(percolates(i, j)){
                        printf("Percolates\n");
                        return 0;
                    }
                }
            }
        }
    }
    printf("Does not percolate\n");
    return 0;
}

int percolates(int i, int j) {
    if (i == N - 1) {
        return 1;
    }
    if (grid[i + 1][j] == '*') {
        return percolates(i + 1, j);
    }
    if (grid[i][j + 1] == '*') {
        return percolates(i, j + 1);
    }
    return 0;
}