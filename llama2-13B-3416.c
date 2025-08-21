//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WIDTH][HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            grid->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void applyRules(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->cells[i][j].x && grid->cells[i][j].y) {
                // Alive cell with two alive neighbors survives
                grid->cells[i][j].x = 1;
            } else if (!grid->cells[i][j].x && grid->cells[i][j].y &&
                       grid->cells[i][j-1].x && grid->cells[i][j+1].x) {
                // Dead cell with three alive neighbors becomes alive
                grid->cells[i][j].x = 1;
            } else {
                grid->cells[i][j].x = 0;
            }
        }
    }
}

void displayGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->cells[i][j].x) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    applyRules(&grid);
    displayGrid(&grid);
    return 0;
}