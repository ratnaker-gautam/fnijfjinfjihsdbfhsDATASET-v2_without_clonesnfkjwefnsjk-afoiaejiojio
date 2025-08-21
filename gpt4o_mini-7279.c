//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    float gCost; // Cost from start to this node
    float hCost; // Heuristic cost to target node
    float fCost; // Total cost
    Point parent; // Parent node in the path
} Node;

Node nodes[MAX_NODES];
bool closedList[WIDTH][HEIGHT];
bool openList[WIDTH][HEIGHT];
float heuristic[WIDTH][HEIGHT];

void initializeHeuristic(Point target) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            heuristic[x][y] = sqrt((x - target.x) * (x - target.x) + (y - target.y) * (y - target.y));
        }
    }
}

bool isValid(Point p) {
    return (p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT);
}

bool isWalkable(Point p, int grid[HEIGHT][WIDTH]) {
    return isValid(p) && grid[p.y][p.x] == 0; // 0 represents walkable
}

void addToOpen(Point pos, float gCost, Point parent) {
    if (openList[pos.x][pos.y]) return;

    Node node = { pos, gCost, heuristic[pos.x][pos.y], gCost + heuristic[pos.x][pos.y], parent };
    nodes[pos.x + pos.y * WIDTH] = node;
    openList[pos.x][pos.y] = true;
}

Point getLowestFCostNode() {
    Point bestNode = { -1, -1 };
    float lowestFCost = INFINITY;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (openList[x][y]) {
                float fCost = nodes[x + y * WIDTH].fCost;
                if (fCost < lowestFCost) {
                    lowestFCost = fCost;
                    bestNode = (Point){ x, y };
                }
            }
        }
    }
    return bestNode;
}

void reconstructPath(Point start, Point target) {
    Point current = target;
    while (current.x != start.x || current.y != start.y) {
        printf("Path: (%d, %d)\n", current.x, current.y);
        current = nodes[current.x + current.y * WIDTH].parent;
    }
    printf("Path: (%d, %d)\n", start.x, start.y); // Start point
}

void aStar(int grid[HEIGHT][WIDTH], Point start, Point target) {
    initializeHeuristic(target);
    addToOpen(start, 0, start);

    while (true) {
        Point current = getLowestFCostNode();
        if (current.x == -1) {
            printf("No path found!\n");
            return; // No path found, exit
        }

        if (current.x == target.x && current.y == target.y) {
            reconstructPath(start, target);
            return; // Path found, exit
        }

        openList[current.x][current.y] = false;
        closedList[current.x][current.y] = true;

        // Explore neighbors
        Point neighbors[4] = { {current.x+1, current.y}, {current.x-1, current.y}, 
                                {current.x, current.y+1}, {current.x, current.y-1} };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            if (isWalkable(neighbor, grid) && !closedList[neighbor.x][neighbor.y]) {
                float gCost = nodes[current.x + current.y * WIDTH].gCost + 1; // Assuming constant cost
                addToOpen(neighbor, gCost, current);
            }
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH] = {
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 0, 1, 1, 0, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 1, 1, 1, 0}
    };

    Point start = { 0, 0 };
    Point target = { 9, 9 };

    aStar(grid, start, target);

    return 0;
}