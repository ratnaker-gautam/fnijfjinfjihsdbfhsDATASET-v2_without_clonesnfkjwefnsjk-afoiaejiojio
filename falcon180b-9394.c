//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20

typedef struct {
    int x;
    int y;
} Cell;

Cell grid[HEIGHT][WIDTH];

void init() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("(%d,%d) ", grid[i][j].x, grid[i][j].y);
        }
        printf("\n");
    }
}

void randomize_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j].x = rand() % HEIGHT;
            grid[i][j].y = rand() % WIDTH;
        }
    }
}

void simulate() {
    int i, j, k;
    for (k = 0; k < 100; k++) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                int count = 0;
                int neighbors[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
                for (int l = 0; l < 4; l++) {
                    int nx = grid[i][j].x + neighbors[l][0];
                    int ny = grid[i][j].y + neighbors[l][1];
                    if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                        count++;
                    }
                }
                if (count == 3 || count == 4) {
                    grid[i][j].x = rand() % HEIGHT;
                    grid[i][j].y = rand() % WIDTH;
                }
            }
        }
        print_grid();
        usleep(100000); // Sleep for 0.1 seconds
    }
}

int main() {
    init();
    randomize_grid();
    simulate();
    return 0;
}