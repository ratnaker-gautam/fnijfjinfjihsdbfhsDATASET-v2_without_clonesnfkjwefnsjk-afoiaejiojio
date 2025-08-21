//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10

#define MAX_OPEN_SET 100

typedef struct {
    int x, y; // Position on grid
} Point;

typedef struct {
    Point point;
    int g; // Cost from start to this point
    int h; // Heuristic cost to goal
    int f; // Total cost
} Node;

Node* openSet[MAX_OPEN_SET];
int openSetCount = 0;
bool closedSet[HEIGHT][WIDTH];
int grid[HEIGHT][WIDTH];

void initGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = 0; // Free space
        }
    }
    // Example obstacles
    grid[2][3] = 1;
    grid[2][4] = 1;
    grid[2][5] = 1;
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

void addToOpenSet(Point point, Point goal, int g) {
    Node* newNode = malloc(sizeof(Node));
    newNode->point = point;
    newNode->g = g;
    newNode->h = heuristic(point, goal);
    newNode->f = newNode->g + newNode->h;

    openSet[openSetCount++] = newNode;
}

void removeFromOpenSet(int index) {
    free(openSet[index]);
    for (int i = index; i < openSetCount - 1; i++) {
        openSet[i] = openSet[i + 1];
    }
    openSetCount--;
}

int lowestIndex() {
    int lowest = 0;
    for (int i = 1; i < openSetCount; i++) {
        if (openSet[i]->f < openSet[lowest]->f) {
            lowest = i;
        }
    }
    return lowest;
}

bool isInClosedSet(Point point) {
    return closedSet[point.y][point.x];
}

void markAsClosed(Point point) {
    closedSet[point.y][point.x] = true;
}

bool isOpenSetEmpty() {
    return openSetCount == 0;
}

bool isGoal(Point point, Point goal) {
    return point.x == goal.x && point.y == goal.y;
}

void findPath(Point start, Point goal) {
    addToOpenSet(start, goal, 0);

    while (!isOpenSetEmpty()) {
        int index = lowestIndex();
        Node* currentNode = openSet[index];

        if (isGoal(currentNode->point, goal)) {
            printf("Path Found: (%d, %d)\n", currentNode->point.x, currentNode->point.y);
            free(currentNode);
            return;
        }

        markAsClosed(currentNode->point);
        removeFromOpenSet(index);

        // Check neighbors: up, down, left, right
        Point directions[] = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };
        for (int i = 0; i < 4; i++) {
            Point neighbor = { currentNode->point.x + directions[i].x, currentNode->point.y + directions[i].y };

            if (neighbor.x < 0 || neighbor.y < 0 || neighbor.x >= WIDTH || neighbor.y >= HEIGHT || grid[neighbor.y][neighbor.x] == 1 || isInClosedSet(neighbor)) {
                continue; // Out of bounds, obstacle, or already evaluated
            }

            int tentativeG = currentNode->g + 1; // Assume cost to neighbor is 1
            bool inOpenSet = false;

            for (int j = 0; j < openSetCount; j++) {
                if (openSet[j]->point.x == neighbor.x && openSet[j]->point.y == neighbor.y) {
                    inOpenSet = true;
                    if (tentativeG < openSet[j]->g) {
                        openSet[j]->g = tentativeG;
                        openSet[j]->f = openSet[j]->g + openSet[j]->h; // Update total cost
                    }
                    break;
                }
            }

            if (!inOpenSet) {
                addToOpenSet(neighbor, goal, tentativeG);
            }
        }

        free(currentNode); // Clean up memory
    }

    printf("No Path Found!\n");
}

int main() {
    initGrid();
    Point start = {0, 0}; // Starting point
    Point goal = {9, 9};  // Ending point

    findPath(start, goal);

    return 0;
}