//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    int row;
    int col;
    int width;
    int height;
} Rectangle;

void printRectangles(Rectangle rectangles[], int numRectangles) {
    for (int i = 0; i < numRectangles; i++) {
        printf("Rectangle %d: (%d,%d) - (%d,%d)\n", i+1, rectangles[i].row, rectangles[i].col, rectangles[i].row + rectangles[i].height - 1, rectangles[i].col + rectangles[i].width - 1);
    }
}

int main() {
    int numRectangles;
    scanf("%d", &numRectangles);

    Rectangle rectangles[numRectangles];

    for (int i = 0; i < numRectangles; i++) {
        scanf("%d %d %d %d", &rectangles[i].row, &rectangles[i].col, &rectangles[i].width, &rectangles[i].height);
    }

    int numCells = 0;
    for (int i = 0; i < numRectangles; i++) {
        numCells += (rectangles[i].width * rectangles[i].height);
    }

    int grid[MAX_ROWS][MAX_COLS] = {0};

    int row = 0;
    int col = 0;
    int coveredCells = 0;

    for (int i = 0; i < numRectangles; i++) {
        while (coveredCells < rectangles[i].width * rectangles[i].height) {
            if (row >= rectangles[i].row && row < rectangles[i].row + rectangles[i].height &&
                col >= rectangles[i].col && col < rectangles[i].col + rectangles[i].width &&
                grid[row][col] == 0) {
                grid[row][col] = 1;
                coveredCells++;
            }
            col++;
        }
        row++;
        col = 0;
    }

    printf("Number of cells covered: %d\n", coveredCells);
    printf("Number of cells in the grid: %d\n", numCells);

    return 0;
}