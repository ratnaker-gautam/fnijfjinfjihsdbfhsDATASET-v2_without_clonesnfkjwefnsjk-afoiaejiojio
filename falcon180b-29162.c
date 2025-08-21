//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50
#define NEIGHBOURS 8

typedef struct {
    int x;
    int y;
    int age;
} cell_t;

void init(cell_t grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].age = 0;
        }
    }
}

void print_grid(cell_t grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].age == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int count_neighbours(cell_t grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                if (grid[nx][ny].age == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

void next_generation(cell_t grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbours = count_neighbours(grid, i, j);
            if (grid[i][j].age == 1 && (neighbours < 2 || neighbours > 3)) {
                grid[i][j].age = 0;
            } else if (grid[i][j].age == 0 && neighbours == 3) {
                grid[i][j].age = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    cell_t grid[HEIGHT][WIDTH];
    init(grid);

    int generation = 0;

    while (1) {
        print_grid(grid);
        next_generation(grid);
        generation++;

        if (generation == 100) {
            break;
        }
    }

    return 0;
}