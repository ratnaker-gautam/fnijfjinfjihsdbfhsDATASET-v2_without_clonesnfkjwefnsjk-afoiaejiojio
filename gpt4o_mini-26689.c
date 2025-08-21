//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 20
#define HEIGHT 15
#define OBSTACLE '#'
#define EMPTY ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    double f, g, h;
    bool walkable;
    struct Node *parent;
} Node;

Node grid[HEIGHT][WIDTH];

void initializeGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].point.x = x;
            grid[y][x].point.y = y;
            grid[y][x].g = INFINITY;
            grid[y][x].h = 0;
            grid[y][x].f = INFINITY;
            grid[y][x].parent = NULL;
            grid[y][x].walkable = true;
        }
    }

    // Create walls (obstacles)
    for (int i = 0; i < HEIGHT; i++) {
        grid[i][5].walkable = false; // Vertical wall
        grid[10][i].walkable = false; // Horizontal wall
    }
}

double heuristic(Point a, Point b) {
    // Manhattan distance
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

bool isValid(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x].walkable);
}

void searchPath(Point start, Point end) {
    Node *openSet[WIDTH * HEIGHT];
    int openSetSize = 0;

    grid[start.y][start.x].g = 0;
    grid[start.y][start.x].h = heuristic(start, end);
    grid[start.y][start.x].f = grid[start.y][start.x].g + grid[start.y][start.x].h;

    openSet[openSetSize++] = &grid[start.y][start.x];

    while (openSetSize > 0) {
        // Find the node with the lowest f value
        Node *current = openSet[0];
        for (int i = 1; i < openSetSize; i++) {
            if (openSet[i]->f < current->f) {
                current = openSet[i];
            }
        }

        // If we reach the end, trace back the path
        if (current->point.x == end.x && current->point.y == end.y) {
            printf("Path found:\n");
            Node *pathNode = current;
            while (pathNode != NULL) {
                printf("(%d, %d) ", pathNode->point.x, pathNode->point.y);
                pathNode = pathNode->parent;
            }
            printf("\n");
            return;
        }

        // Remove current from openSet
        for (int i = 0; i < openSetSize; i++) {
            if (openSet[i] == current) {
                openSet[i] = openSet[--openSetSize]; // Remove current
                break;
            }
        }

        // Explore neighbors
        Point directions[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            Point neighborPoint = {current->point.x + directions[i].x, current->point.y + directions[i].y};
            if (isValid(neighborPoint.x, neighborPoint.y)) {
                Node *neighbor = &grid[neighborPoint.y][neighborPoint.x];
                double tentative_g = current->g + 1; // Assuming uniform cost

                if (tentative_g < neighbor->g) {
                    neighbor->parent = current;
                    neighbor->g = tentative_g;
                    neighbor->h = heuristic(neighborPoint, end);
                    neighbor->f = neighbor->g + neighbor->h;

                    // Add to openSet if not already present
                    bool inOpenSet = false;
                    for (int j = 0; j < openSetSize; j++) {
                        if (openSet[j] == neighbor) {
                            inOpenSet = true;
                            break;
                        }
                    }
                    if (!inOpenSet) {
                        openSet[openSetSize++] = neighbor;
                    }
                }
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    initializeGrid();

    Point start = {0, 0};
    Point end = {WIDTH - 1, HEIGHT - 1};

    grid[start.y][start.x].walkable = true; 
    grid[end.y][end.x].walkable = true; 

    searchPath(start, end);
    return 0;
}