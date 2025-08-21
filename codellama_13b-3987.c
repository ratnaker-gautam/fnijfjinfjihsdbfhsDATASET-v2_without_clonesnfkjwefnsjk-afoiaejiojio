//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define CELL_SIZE 2

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    int width;
    int height;
    Cell cells[WIDTH][HEIGHT];
} Grid;

void initGrid(Grid* grid) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid->cells[i][j].x = i;
            grid->cells[i][j].y = j;
        }
    }
}

void updateGrid(Grid* grid) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int numNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) continue;
                    int x = (i + k + WIDTH) % WIDTH;
                    int y = (j + l + HEIGHT) % HEIGHT;
                    if (grid->cells[x][y].x == i && grid->cells[x][y].y == j) numNeighbors++;
                }
            }
            if (numNeighbors == 3) {
                grid->cells[i][j].x = i;
                grid->cells[i][j].y = j;
            } else if (numNeighbors == 2) {
                grid->cells[i][j].x = i;
                grid->cells[i][j].y = j;
            } else {
                grid->cells[i][j].x = -1;
                grid->cells[i][j].y = -1;
            }
        }
    }
}

void renderGrid(Grid* grid) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid->cells[i][j].x == -1 && grid->cells[i][j].y == -1) {
                printf(" ");
            } else {
                printf("X");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    for (int i = 0; i < 1000; i++) {
        updateGrid(&grid);
        renderGrid(&grid);
        sleep(1);
    }
    return 0;
}