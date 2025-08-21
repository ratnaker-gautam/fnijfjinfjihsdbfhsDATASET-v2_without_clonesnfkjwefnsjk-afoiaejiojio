//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *nodes;
    int size;
    int capacity;
} PointList;

typedef struct {
    Point point;
    float gCost;
    float hCost;
    float fCost;
    bool isOpen;
} Node;

Node grid[HEIGHT][WIDTH];

PointList openSet;
PointList closedSet;

PointList createPointList(int capacity) {
    PointList list;
    list.nodes = malloc(capacity * sizeof(Point));
    list.size = 0;
    list.capacity = capacity;
    return list;
}

void addPoint(PointList *list, Point p) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->nodes = realloc(list->nodes, list->capacity * sizeof(Point));
    }
    list->nodes[list->size++] = p;
}

bool isInList(PointList *list, Point p) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == p.x && list->nodes[i].y == p.y)
            return true;
    }
    return false;
}

float heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void initializeGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].point.x = x;
            grid[y][x].point.y = y;
            grid[y][x].gCost = INFINITY;
            grid[y][x].hCost = 0;
            grid[y][x].fCost = INFINITY;
            grid[y][x].isOpen = false;
        }
    }
}

void cleanup(PointList *list) {
    free(list->nodes);
}

void aStar(Point start, Point goal) {
    grid[start.y][start.x].gCost = 0;
    grid[start.y][start.x].hCost = heuristic(start, goal);
    grid[start.y][start.x].fCost = grid[start.y][start.x].hCost;
    
    addPoint(&openSet, start);
    grid[start.y][start.x].isOpen = true;

    while (openSet.size > 0) {
        int lowestIndex = 0;
        for (int i = 1; i < openSet.size; i++) {
            if (grid[openSet.nodes[i].y][openSet.nodes[i].x].fCost < 
                grid[openSet.nodes[lowestIndex].y][openSet.nodes[lowestIndex].x].fCost) {
                lowestIndex = i;
            }
        }
        
        Point current = openSet.nodes[lowestIndex];
        if (current.x == goal.x && current.y == goal.y) {
            printf("Path found!\n");
            return;
        }

        // Move current node to closed set
        addPoint(&closedSet, current);
        openSet.nodes[lowestIndex] = openSet.nodes[--openSet.size];

        // Check neighboring nodes
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx == 0 && dy == 0) continue;  // Skip the current node
                if (dx != 0 && dy != 0) continue;  // Skip diagonals
                
                int neighborX = current.x + dx;
                int neighborY = current.y + dy;
                
                if (neighborX < 0 || neighborX >= WIDTH || neighborY < 0 || neighborY >= HEIGHT) {
                    continue; // Out of bounds
                }
                if (isInList(&closedSet, grid[neighborY][neighborX].point)) {
                    continue; // Already evaluated
                }

                float tentativeGCost = grid[current.y][current.x].gCost + 1;
                if (!isInList(&openSet, grid[neighborY][neighborX].point)) {
                    addPoint(&openSet, grid[neighborY][neighborX].point);
                    grid[neighborY][neighborX].hCost = heuristic(grid[neighborY][neighborX].point, goal);
                    grid[neighborY][neighborX].isOpen = true;
                } else if (tentativeGCost >= grid[neighborY][neighborX].gCost) {
                    continue; // Not a better path
                }
                
                grid[neighborY][neighborX].gCost = tentativeGCost;
                grid[neighborY][neighborX].fCost = grid[neighborY][neighborX].gCost + grid[neighborY][neighborX].hCost;
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    Point start = {.x = 0, .y = 0};
    Point goal = {.x = 7, .y = 5};

    initializeGrid();

    // Initialize a few obstacles for testing.
    grid[2][3].gCost = -1;
    grid[3][3].gCost = -1;
    grid[4][3].gCost = -1;

    openSet = createPointList(10);
    closedSet = createPointList(10);

    aStar(start, goal);

    cleanup(&openSet);
    cleanup(&closedSet);
    
    return 0;
}