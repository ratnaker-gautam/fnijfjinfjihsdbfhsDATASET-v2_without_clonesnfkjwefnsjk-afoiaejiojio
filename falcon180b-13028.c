//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: puzzling
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROW 30
#define COL 40

typedef struct {
    int row;
    int col;
    int age;
} Cell;

Cell grid[ROW][COL];

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].row = i;
            grid[i][j].col = j;
            grid[i][j].age = rand() % 10;
        }
    }
}

void draw() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j].age == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    Cell newGrid[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k!= 0 || l!= 0) && grid[(i + k + ROW) % ROW][(j + l + COL) % COL].age == 1) {
                        neighbors++;
                    }
                }
            }
            if (grid[i][j].age == 1) {
                if (neighbors < 2) {
                    newGrid[i][j].age = 0;
                } else if (neighbors > 3) {
                    newGrid[i][j].age = 0;
                } else {
                    newGrid[i][j].age = 1;
                }
            } else {
                if (neighbors == 3) {
                    newGrid[i][j].age = 1;
                }
            }
        }
    }
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int main() {
    init();
    int choice;
    while (1) {
        draw();
        printf("\nPress 1 to continue or any other key to exit: ");
        scanf("%d", &choice);
        if (choice!= 1) {
            break;
        }
        nextGeneration();
    }
    return 0;
}