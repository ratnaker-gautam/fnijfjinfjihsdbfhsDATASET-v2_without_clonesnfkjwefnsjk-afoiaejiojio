//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct Cell {
    int x;
    int y;
    int g;
    int h;
};

void initialize(struct Cell* cells, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            struct Cell cell;
            cell.x = i;
            cell.y = j;
            cell.g = INT_MAX;
            cell.h = 0;
            cells[i * cols + j] = cell;
        }
    }
}

int dijkstra(struct Cell* cells, int rows, int cols, struct Cell start, struct Cell goal) {
    int *dist = (int*)malloc(sizeof(int) * rows * cols);
    int *prev = (int*)malloc(sizeof(int) * rows * cols);
    int min_dist;
    int curr_cell;

    for (int i = 0; i < rows * cols; i++) {
        dist[i] = INT_MAX;
        prev[i] = -1;
    }

    dist[start.x * cols + start.y] = 0;
    prev[start.x * cols + start.y] = -1;

    for (int i = 0; i < rows * cols; i++) {
        min_dist = INT_MAX;
        curr_cell = -1;

        for (int j = 0; j < rows * cols; j++) {
            if (dist[j] < min_dist) {
                min_dist = dist[j];
                curr_cell = j;
            }
        }

        for (int j = 0; j < rows * cols; j++) {
            if (dist[j] == min_dist + 1) {
                if (cells[j].x == curr_cell && cells[j].y == goal.x * cols + goal.y) {
                    return min_dist;
                } else if (cells[j].x == curr_cell && cells[j].y == goal.x * cols + goal.y + 1) {
                    if (prev[goal.x * cols + goal.y] == -1) {
                        dist[j] = min_dist + 1;
                        prev[j] = curr_cell;
                    }
                } else if (cells[j].x == curr_cell + 1 && cells[j].y == goal.x * cols + goal.y) {
                    if (prev[goal.x * cols + goal.y - 1] == -1) {
                        dist[j] = min_dist + 1;
                        prev[j] = curr_cell;
                    }
                } else if (cells[j].x == curr_cell - 1 && cells[j].y == goal.x * cols + goal.y) {
                    if (prev[goal.x * cols + goal.y + 1] == -1) {
                        dist[j] = min_dist + 1;
                        prev[j] = curr_cell;
                    }
                } else if (cells[j].x == curr_cell && cells[j].y == goal.x * cols + goal.y + 1) {
                    if (prev[goal.x * cols + goal.y + 1] == -1) {
                        dist[j] = min_dist + 1;
                        prev[j] = curr_cell;
                    }
                } else if (cells[j].x == curr_cell + 1 && cells[j].y == goal.x * cols + goal.y + 1) {
                    if (prev[goal.x * cols + goal.y + 2] == -1) {
                        dist[j] = min_dist + 1;
                        prev[j] = curr_cell;
                    }
                } else if (cells[j].x == curr_cell - 1 && cells[j].y == goal.x * cols + goal.y + 1) {
                    if (prev[goal.x * cols + goal.y + 2] == -1) {
                        dist[j] = min_dist + 1;
                        prev[j] = curr_cell;
                    }
                }
            }
        }
    }

    return INT_MAX;
}

int main() {
    int rows = 10;
    int cols = 10;
    struct Cell start;
    struct Cell goal;
    struct Cell cells[rows * cols];
    initialize(cells, rows, cols);
    start.x = 0;
    start.y = 0;
    goal.x = 9;
    goal.y = 9;
    int min_dist = dijkstra(cells, rows, cols, start, goal);
    printf("Minimum distance: %d\n", min_dist);
    return 0;
}