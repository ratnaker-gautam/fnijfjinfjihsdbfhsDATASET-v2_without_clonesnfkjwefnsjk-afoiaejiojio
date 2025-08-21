//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define MAX_TEMP 100
#define MIN_TEMP 0

typedef struct {
    int x;
    int y;
    int temp;
} Cell;

void init(Cell grid[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].temp = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
        }
    }
}

void print_grid(Cell grid[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j].temp);
        }
        printf("\n");
    }
}

void step(Cell grid[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int sum = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    sum += grid[i + k][j + l].temp;
                }
            }
            grid[i][j].temp = (grid[i][j].temp + sum) / 9;
        }
    }
}

int main() {
    srand(time(NULL));
    Cell grid[HEIGHT][WIDTH];
    init(grid);
    int iterations = 0;
    while (iterations < 100) {
        print_grid(grid);
        step(grid);
        iterations++;
        usleep(100000);
    }
    return 0;
}