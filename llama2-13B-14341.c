//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define CELL_SIZE 10

typedef struct {
    int x;
    int y;
    int state;
} Cell;

Cell cells[GRID_SIZE][GRID_SIZE];

void initGrid(void);
void updateGrid(void);
void drawGrid(void);

int main(void) {
    srand(time(NULL));
    initGrid();
    for (int i = 0; i < 100; i++) {
        updateGrid();
    }
    drawGrid();
    return 0;
}

void initGrid(void) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            cells[i][j].x = i * CELL_SIZE;
            cells[i][j].y = j * CELL_SIZE;
            cells[i][j].state = (i + j) % 4;
        }
    }
}

void updateGrid(void) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (cells[i][j].state == 0) { // alive
                if (rand() % 2 == 0) { // born
                    cells[i][j].state = 1; // born
                } else { // died
                    cells[i][j].state = 2; // died
                }
            } else if (cells[i][j].state == 1) { // born
                cells[i][j].state = 3; // died
            } else if (cells[i][j].state == 2) { // died
                cells[i][j].state = 0; // alive
            }
            if (cells[i][j].state == 3) { // died
                cells[i][j].state = 1; // born
            }
            if (cells[i][j].state == 1) { // born
                cells[i][j].state = 2; // died
            }
        }
    }
}

void drawGrid(void) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            switch (cells[i][j].state) {
                case 0:
                    printf("A");
                    break;
                case 1:
                    printf("B");
                    break;
                case 2:
                    printf("C");
                    break;
                case 3:
                    printf("D");
                    break;
                default:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }
}