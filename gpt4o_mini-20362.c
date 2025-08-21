//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLES 15

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    float gCost;
    float hCost;
    float fCost;
    bool walkable;
    struct Node* parent;
} Node;

Node grid[WIDTH][HEIGHT];

void initializeGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].point.x = i;
            grid[i][j].point.y = j;
            grid[i][j].gCost = INFINITY;
            grid[i][j].hCost = 0;
            grid[i][j].fCost = INFINITY;
            grid[i][j].walkable = true;
            grid[i][j].parent = NULL;
        }
    }

    // Randomly place obstacles
    for (int i = 0; i < OBSTACLES; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        grid[x][y].walkable = false;
    }
}

float heuristic(Point a, Point b) {
    // Using Manhattan distance as heuristic
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void addNeighbors(Node* current, Node* openSet[], int* openCount) {
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    for (int i = 0; i < 4; i++) {
        int newX = current->point.x + directions[i][0];
        int newY = current->point.y + directions[i][1];
        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
            if (grid[newX][newY].walkable) {
                openSet[(*openCount)++] = &grid[newX][newY];
            }
        }
    }
}

void aStar(Point start, Point goal) {
    Node* openSet[WIDTH * HEIGHT];
    int openCount = 0;

    grid[start.x][start.y].gCost = 0;
    grid[start.x][start.y].fCost = heuristic(start, goal);
    
    openSet[openCount++] = &grid[start.x][start.y];

    while (openCount > 0) {
        // Find the node with the lowest fCost
        Node* current = openSet[0];
        int currentIndex = 0;

        for (int i = 1; i < openCount; i++) {
            if (openSet[i]->fCost < current->fCost) {
                current = openSet[i];
                currentIndex = i;
            }
        }

        if (current->point.x == goal.x && current->point.y == goal.y) {
            // Path found; Backtrack to get the full path
            Node* pathNode = current;
            printf("Path found:\n");
            while (pathNode != NULL) {
                printf("(%d, %d) ", pathNode->point.x, pathNode->point.y);
                pathNode = pathNode->parent;
            }
            printf("\n");
            return;
        }

        // Remove current from openSet
        openSet[currentIndex] = openSet[--openCount];
        
        Node* neighbors[4];
        int neighborCount = 0;
        addNeighbors(current, neighbors, &neighborCount);

        for (int i = 0; i < neighborCount; i++) {
            Node* neighbor = neighbors[i];
            float tentativeGCost = current->gCost + 1;

            if (tentativeGCost < neighbor->gCost) {
                neighbor->parent = current;
                neighbor->gCost = tentativeGCost;
                neighbor->hCost = heuristic(neighbor->point, goal);
                neighbor->fCost = neighbor->gCost + neighbor->hCost;

                // Check if it's already in the open set
                bool found = false;
                for (int j = 0; j < openCount; j++) {
                    if (openSet[j] == neighbor) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    openSet[openCount++] = neighbor;
                }
            }
        }
    }
    printf("No path found.\n");
}

void printGrid() {
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            if (grid[i][j].walkable) {
                printf(". ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initializeGrid();

    printf("Grid:\n");
    printGrid();

    Point start = {0, 0};
    Point goal = {WIDTH - 1, HEIGHT - 1};
    aStar(start, goal);

    return 0;
}