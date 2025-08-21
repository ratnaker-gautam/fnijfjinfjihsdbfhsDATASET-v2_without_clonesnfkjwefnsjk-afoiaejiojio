//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *points;
    int length;
    int capacity;
} Path;

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    bool visited[GRID_SIZE][GRID_SIZE];
} Grid;

// Function prototypes
void initializeGrid(Grid *g);
void displayGrid(Grid *g);
bool isValidMove(Grid *g, int x, int y);
void resetVisited(Grid *g);
bool findPath(Grid *g, Point start, Point end, Path *path);
void freePath(Path *path);
void printPath(Path *path);

int main(void) {
    Grid grid;
    initializeGrid(&grid);
    displayGrid(&grid);

    Point start = {0, 0}, end = {GRID_SIZE - 1, GRID_SIZE - 1};
    Path path;
    path.points = malloc(GRID_SIZE * GRID_SIZE * sizeof(Point));
    path.length = 0;
    path.capacity = GRID_SIZE * GRID_SIZE;

    if (findPath(&grid, start, end, &path)) {
        printf("Path found:\n");
        printPath(&path);
    } else {
        printf("No path found from (%d, %d) to (%d, %d).\n", start.x, start.y, end.x, end.y);
    }

    freePath(&path);
    return 0;
}

void initializeGrid(Grid *g) {
    memset(g->grid, 0, sizeof(g->grid));
    memset(g->visited, false, sizeof(g->visited));

    // Set some obstacles (represented by -1)
    g->grid[2][3] = -1;
    g->grid[3][3] = -1;
    g->grid[4][3] = -1;
    g->grid[1][1] = -1;
}

void displayGrid(Grid *g) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (g->grid[i][j] == -1) {
                printf(" # ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

bool isValidMove(Grid *g, int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && g->grid[x][y] != -1 && !g->visited[x][y]);
}

void resetVisited(Grid *g) {
    memset(g->visited, false, sizeof(g->visited));
}

bool findPath(Grid *g, Point start, Point end, Path *path) {
    if (start.x == end.x && start.y == end.y) {
        path->points[path->length++] = start;
        return true;
    }

    if (!isValidMove(g, start.x, start.y)) {
        return false;
    }

    g->visited[start.x][start.y] = true;
    path->points[path->length++] = start;

    // Explore right, down, left, up
    Point directions[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    for (int i = 0; i < 4; i++) {
        Point next = {start.x + directions[i].x, start.y + directions[i].y};
        if (findPath(g, next, end, path)) {
            return true;
        }
    }

    // Backtrack
    g->visited[start.x][start.y] = false;
    path->length--; // Remove the last point
    return false;
}

void freePath(Path *path) {
    free(path->points);
}

void printPath(Path *path) {
    for (int i = 0; i < path->length; i++) {
        printf("(%d, %d)", path->points[i].x, path->points[i].y);
        if (i < path->length - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}