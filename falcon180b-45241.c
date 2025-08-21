//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops = 0;
int connectedComponent = 0;

void init() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x = rand() % ROWS;
    int y = rand() % COLS;

    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        numDrops++;
    }
}

void checkConnectivity() {
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                connectedComponent++;
                for (int k = 0; k < 4; k++) {
                    int nx = i + dx[k];
                    int ny = j + dy[k];

                    if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && grid[nx][ny] == 0) {
                        grid[nx][ny] = 1;
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();

    for (int i = 0; i < DROPS; i++) {
        percolate();
    }

    draw();

    printf("Number of drops: %d\n", numDrops);
    printf("Number of connected components: %d\n", connectedComponent);

    return 0;
}