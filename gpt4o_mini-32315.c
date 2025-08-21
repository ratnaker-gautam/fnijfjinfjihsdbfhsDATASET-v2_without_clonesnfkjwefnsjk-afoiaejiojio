//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>

#define CITY_SIZE 10
#define OBSTACLE '#'
#define PASSAGE '.'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent;
    int gCost;
    int hCost;
    int fCost;
} Node;

Node grid[CITY_SIZE][CITY_SIZE];
bool closedSet[CITY_SIZE][CITY_SIZE];
bool openSet[CITY_SIZE][CITY_SIZE];

Point start = {0, 0};
Point goal = {9, 9};

void initGrid() {
    for (int i = 0; i < CITY_SIZE; i++) {
        for (int j = 0; j < CITY_SIZE; j++) {
            grid[i][j].gCost = INT_MAX;
            grid[i][j].hCost = 0;
            grid[i][j].fCost = INT_MAX;
            closedSet[i][j] = false;
            openSet[i][j] = false;
        }
    }
}

void placeObstacles() {
    // Creating a maze-like structure
    char city[CITY_SIZE][CITY_SIZE] = {
        {PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE},
        {PASSAGE, OBSTACLE, OBSTACLE, OBSTACLE, PASSAGE, OBSTACLE, PASSAGE, OBSTACLE, OBSTACLE, PASSAGE},
        {PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, OBSTACLE, PASSAGE, PASSAGE, PASSAGE, PASSAGE},
        {OBSTACLE, OBSTACLE, OBSTACLE, PASSAGE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, PASSAGE},
        {PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, OBSTACLE, PASSAGE},
        {PASSAGE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, PASSAGE, OBSTACLE, OBSTACLE, PASSAGE},
        {PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE},
        {PASSAGE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, PASSAGE, OBSTACLE},
        {PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE, PASSAGE},
        {OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, PASSAGE, PASSAGE}
    };
    
    for (int i = 0; i < CITY_SIZE; i++) {
        for (int j = 0; j < CITY_SIZE; j++) {
            if (city[i][j] == OBSTACLE) {
                closedSet[i][j] = true;
            }
        }
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addToOpenSet(Point p) {
    openSet[p.x][p.y] = true;
}

void removeFromOpenSet(Point p) {
    openSet[p.x][p.y] = false;
}

bool isInOpenSet(Point p) {
    return openSet[p.x][p.y];
}

bool isInClosedSet(Point p) {
    return closedSet[p.x][p.y];
}

bool isValidPoint(Point p) {
    return (p.x >= 0 && p.x < CITY_SIZE && p.y >= 0 && p.y < CITY_SIZE);
}

void constructPath(Point current) {
    printf("Path found:\n");
    while (current.x != start.x || current.y != start.y) {
        printf("(%d, %d) <- ", current.x, current.y);
        current = grid[current.x][current.y].parent;
    }
    printf("(%d, %d)\n", start.x, start.y);
}

void aStar() {
    addToOpenSet(start);
    grid[start.x][start.y].gCost = 0;
    grid[start.x][start.y].hCost = heuristic(start, goal);
    grid[start.x][start.y].fCost = grid[start.x][start.y].hCost;

    while (1) {
        Point current = { -1, -1 };
        int lowestFCost = INT_MAX;

        // Find the point in openSet with the lowest fCost
        for (int i = 0; i < CITY_SIZE; i++) {
            for (int j = 0; j < CITY_SIZE; j++) {
                if (isInOpenSet((Point){i, j}) && grid[i][j].fCost < lowestFCost) {
                    lowestFCost = grid[i][j].fCost;
                    current = (Point){i, j};
                }
            }
        }

        if (current.x == -1) {
            printf("No path found\n");
            return;
        }

        if (current.x == goal.x && current.y == goal.y) {
            constructPath(current);
            return;
        }

        removeFromOpenSet(current);
        closedSet[current.x][current.y] = true;

        // Explore neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) == abs(dy)) continue; // Skip diagonal movement
                Point neighbor = { current.x + dx, current.y + dy };

                if (!isValidPoint(neighbor) || isInClosedSet(neighbor)) continue;

                int tentativeGCost = grid[current.x][current.y].gCost + 1;
                if (!isInOpenSet(neighbor) || tentativeGCost < grid[neighbor.x][neighbor.y].gCost) {
                    grid[neighbor.x][neighbor.y].gCost = tentativeGCost;
                    grid[neighbor.x][neighbor.y].hCost = heuristic(neighbor, goal);
                    grid[neighbor.x][neighbor.y].fCost = grid[neighbor.x][neighbor.y].gCost + grid[neighbor.x][neighbor.y].hCost;
                    grid[neighbor.x][neighbor.y].parent = current;

                    if (!isInOpenSet(neighbor)) {
                        addToOpenSet(neighbor);
                    }
                }
            }
        }
    }
}

int main() {
    initGrid();
    placeObstacles();
    aStar();
    return 0;
}