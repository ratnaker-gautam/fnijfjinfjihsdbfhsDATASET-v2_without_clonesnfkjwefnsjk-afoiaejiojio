//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // grid size

typedef struct {
    int x, y;
} Point;

int grid[N][N]; // 0: blocked, 1: open

int main() {
    srand(time(NULL));

    // create a surreal grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // the dreaming liquid seeps through the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                Point p = {i, j};
                dream_seep(&p);
            }
        }
    }

    // print the final grid
    printf("The surreal grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void dream_seep(Point *p) {
    int x = p->x;
    int y = p->y;

    // the liquid flows down and to the sides
    if (x < N - 1 && grid[x + 1][y] == 0) {
        grid[x + 1][y] = 1;
        dream_seep(&(Point){x + 1, y});
    }
    if (y < N - 1 && grid[x][y + 1] == 0) {
        grid[x][y + 1] = 1;
        dream_seep(&(Point){x, y + 1});
    }
    if (x > 0 && grid[x - 1][y] == 0) {
        grid[x - 1][y] = 1;
        dream_seep(&(Point){x - 1, y});
    }
    if (y > 0 && grid[x][y - 1] == 0) {
        grid[x][y - 1] = 1;
        dream_seep(&(Point){x, y - 1});
    }

    // the liquid evaporates in the corners
    if (x == 0 || y == 0 || x == N - 1 || y == N - 1) {
        grid[x][y] = 0;
    }
}