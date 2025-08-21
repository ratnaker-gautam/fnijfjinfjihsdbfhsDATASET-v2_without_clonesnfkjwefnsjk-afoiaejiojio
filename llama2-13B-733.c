//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define GRATITUDE_WIDTH 10
#define GRATITUDE_HEIGHT 10

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

typedef struct {
    Cell grid[GRATITUDE_WIDTH][GRATITUDE_HEIGHT];
} GameState;

void initGrid(GameState* state) {
    for (int i = 0; i < GRATITUDE_WIDTH; i++) {
        for (int j = 0; j < GRATITUDE_HEIGHT; j++) {
            state->grid[i][j].x = i;
            state->grid[i][j].y = j;
            state->grid[i][j].alive = 1;
        }
    }
}

void drawGrid(GameState* state) {
    for (int i = 0; i < GRATITUDE_WIDTH; i++) {
        for (int j = 0; j < GRATITUDE_HEIGHT; j++) {
            if (state->grid[i][j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

void updateGrid(GameState* state) {
    for (int i = 0; i < GRATITUDE_WIDTH; i++) {
        for (int j = 0; j < GRATITUDE_HEIGHT; j++) {
            int aliveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0 || i + k < 0 || j + l < 0 || i + k >= GRATITUDE_WIDTH || j + l >= GRATITUDE_HEIGHT) {
                        continue;
                    }
                    if (state->grid[i + k][j + l].alive) {
                        aliveNeighbors++;
                    }
                }
            }
            state->grid[i][j].alive = (aliveNeighbors == 2) ? 1 : 0;
        }
    }
}

int main() {
    GameState state;
    initGrid(&state);

    for (int i = 0; i < 100; i++) {
        updateGrid(&state);
        drawGrid(&state);
    }

    return 0;
}