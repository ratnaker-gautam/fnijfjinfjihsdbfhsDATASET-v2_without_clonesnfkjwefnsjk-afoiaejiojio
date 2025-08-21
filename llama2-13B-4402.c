//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

typedef struct {
    Cell cells[WIDTH * HEIGHT];
} Grid;

void initGrid(Grid *g) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            g->cells[i * HEIGHT + j].x = i;
            g->cells[i * HEIGHT + j].y = j;
            g->cells[i * HEIGHT + j].alive = (i % 2 == 0) && (j % 2 == 0);
        }
    }
}

void applyRules(Grid *g) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int aliveNeighbors = countAliveNeighbors(g, i, j);
            if (aliveNeighbors < 2) {
                g->cells[i * HEIGHT + j].alive = 0;
            } else if (aliveNeighbors > 3) {
                g->cells[i * HEIGHT + j].alive = 0;
            } else {
                g->cells[i * HEIGHT + j].alive = 1;
            }
        }
    }
}

int countAliveNeighbors(Grid *g, int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT) {
                if (g->cells[x + i * HEIGHT + y + j].alive) {
                    count++;
                }
            }
        }
    }
    return count;
}

void displayGrid(Grid *g) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (g->cells[i * HEIGHT + j].alive) {
                printf("1");
            } else {
                printf("0");
            }
        }
        printf("\n");
    }
}

int main() {
    Grid g;
    initGrid(&g);
    applyRules(&g);
    displayGrid(&g);
    return 0;
}