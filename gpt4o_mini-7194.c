//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point parent;
    int gCost;
    int hCost;
    int fCost;
    bool walkable;
} Node;

Node grid[GRID_SIZE][GRID_SIZE];

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

void initGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].parent = (Point){-1, -1}; // No parent initially
            grid[i][j].gCost = 0;
            grid[i][j].hCost = 0;
            grid[i][j].fCost = 0;
            grid[i][j].walkable = true; // Initially all walkable

            // Add obstacles
            if ((i + j) % 3 == 0) { // Simple condition for obstacles
                grid[i][j].walkable = false;
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (!grid[i][j].walkable) {
                printf(" X "); // Obstacle
            } else {
                printf(" . "); // Walkable space
            }
        }
        printf("\n");
    }
}

bool isValid(int x, int y) {
    return (x >= 0 && y >= 0 && x < GRID_SIZE && y < GRID_SIZE && grid[x][y].walkable);
}

void findPath(Point start, Point goal) {
    Node* openSet[GRID_SIZE * GRID_SIZE];
    int openSetCount = 0;

    openSet[openSetCount++] = &grid[start.x][start.y];

    while (openSetCount > 0) {
        // Step 1: Find the node with the lowest fCost
        int lowestIndex = 0;
        for (int i = 1; i < openSetCount; i++) {
            if (openSet[i]->fCost < openSet[lowestIndex]->fCost ||
                (openSet[i]->fCost == openSet[lowestIndex]->fCost && openSet[i]->hCost < openSet[lowestIndex]->hCost)) {
                lowestIndex = i;
            }
        }

        Node* current = openSet[lowestIndex];

        // Step 2: Check if we've reached the goal
        if (current->parent.x == goal.x && current->parent.y == goal.y) {
            // Goal reached
            printf("Path found:\n");
            Point curr = current->parent;
            while (curr.x != start.x || curr.y != start.y) {
                printf("(%d, %d) <- ", curr.x, curr.y);
                curr = grid[curr.x][curr.y].parent;
            }
            printf("(%d, %d)\n", start.x, start.y);
            return;
        }

        // Step 3: Move current to closedSet (not shown here, for simplicity's sake)

        // Step 4: Explore neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx != 0 && dy != 0) || (dx == 0 && dy == 0)) continue; // Skip diagonal other than cardinal

                int newX = current->parent.x + dx;
                int newY = current->parent.y + dy;

                if (isValid(newX, newY)) {
                    int gCost = current->gCost + 1; // Cost from start to neighbor
                    int hCost = heuristic((Point){newX, newY}, goal);
                    int fCost = gCost + hCost;

                    // If this path to neighbor is better than any previous one, record it
                    if (grid[newX][newY].gCost == 0 || gCost < grid[newX][newY].gCost) {
                        grid[newX][newY].gCost = gCost;
                        grid[newX][newY].hCost = hCost;
                        grid[newX][newY].fCost = fCost;
                        grid[newX][newY].parent = current->parent;
                        openSet[openSetCount++] = &grid[newX][newY];
                    }
                }
            }
        }
    }
    printf("No Path found!\n");
}

int main() {
    initGrid(); // Initialize grid and obstacles
    printf("Grid Layout:\n");
    printGrid();

    Point start = {0, 0}; // Starting point
    Point goal = {9, 9}; // Goal point

    findPath(start, goal); // Find path from start to goal

    return 0;
}