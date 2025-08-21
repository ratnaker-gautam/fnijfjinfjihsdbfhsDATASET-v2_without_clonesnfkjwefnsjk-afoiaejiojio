//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRID_LEN 10
#define P_BLOCK 0.5

typedef struct {
    int x;
    int y;
} Point;

Point* newPoint(int x, int y) {
    Point* point = (Point*)malloc(sizeof(Point));
    point->x = x;
    point->y = y;
    return point;
}

int getGridValue(int grid[GRID_LEN][GRID_LEN], Point* point) {
    return grid[point->x][point->y];
}

void setGridValue(int grid[GRID_LEN][GRID_LEN], Point* point, int value) {
    grid[point->x][point->y] = value;
}

Point* getNeighbor(Point* point, int direction) {
    Point* neighbor = newPoint(point->x, point->y);
    if (direction == 0) {
        neighbor->x--;
    } else if (direction == 1) {
        neighbor->y++;
    } else if (direction == 2) {
        neighbor->x++;
    } else if (direction == 3) {
        neighbor->y--;
    }
    return neighbor;
}

int isNeighborBlocked(int grid[GRID_LEN][GRID_LEN], Point* point, int direction) {
    Point* neighbor = getNeighbor(point, direction);
    return getGridValue(grid, neighbor) == 1;
}

int isPointBlocked(int grid[GRID_LEN][GRID_LEN], Point* point) {
    for (int i = 0; i < 4; i++) {
        if (isNeighborBlocked(grid, point, i)) {
            return 1;
        }
    }
    return 0;
}

void printGrid(int grid[GRID_LEN][GRID_LEN]) {
    for (int i = 0; i < GRID_LEN; i++) {
        for (int j = 0; j < GRID_LEN; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int grid[GRID_LEN][GRID_LEN];

    for (int i = 0; i < GRID_LEN; i++) {
        for (int j = 0; j < GRID_LEN; j++) {
            grid[i][j] = (rand() / (double)RAND_MAX) < P_BLOCK;
        }
    }

    Point* start = newPoint(0, 0);
    Point* end = newPoint(GRID_LEN - 1, GRID_LEN - 1);

    int path[GRID_LEN][GRID_LEN];
    for (int i = 0; i < GRID_LEN; i++) {
        for (int j = 0; j < GRID_LEN; j++) {
            path[i][j] = 0;
        }
    }

    int found = 0;
    int steps = 0;

    while (!found && steps < GRID_LEN * GRID_LEN) {
        if (getGridValue(grid, start) == 1 || isPointBlocked(grid, start)) {
            start = getNeighbor(start, (rand() % 4));
            continue;
        }

        setGridValue(path, start, 1);

        if (start->x == end->x && start->y == end->y) {
            found = 1;
            break;
        }

        for (int i = 0; i < 4; i++) {
            Point* neighbor = getNeighbor(start, i);
            if (getGridValue(grid, neighbor) == 0 && getGridValue(path, neighbor) == 0) {
                start = neighbor;
                break;
            }
        }

        steps++;
    }

    if (found) {
        printf("Path found in %d steps.\n", steps);
        printGrid(path);
    } else {
        printf("No path found.\n");
    }

    return 0;
}