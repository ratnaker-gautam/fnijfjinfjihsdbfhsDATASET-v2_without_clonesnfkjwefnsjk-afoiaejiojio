//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '1'
#define FREE_SPACE '0'
#define PATH 'P'
#define START 'S'
#define TARGET 'T'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int gCost; // Cost from start
    int hCost; // Estimated cost to target
    int fCost; // Total cost
    Point *parent;
} Node;

char grid[HEIGHT][WIDTH] = {
    {'0', '0', '0', '0', '1', '0', '0', '0', '0', '0'},
    {'0', '1', '1', '0', '1', '0', '1', '1', '1', '0'},
    {'0', '0', '0', '0', '0', '0', '1', '0', '0', '0'},
    {'0', '1', '1', '1', '1', '0', '1', '1', '1', '0'},
    {'0', '0', '0', '0', '0', '0', '0', '1', '0', '0'},
    {'0', '1', '1', '1', '1', '1', '0', '1', '1', '0'},
    {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
    {'0', '1', '1', '1', '1', '1', '1', '1', '1', '0'},
    {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
    {'0', '1', '1', '1', '0', '1', '1', '0', 'T', '0'}
};

Point start = {0, 0}; // Start position
Point target = {9, 8}; // Target position

double heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

Node* createNode(Point point, Node* parent) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->point = point;
    newNode->gCost = parent ? parent->gCost + 1 : 0; 
    newNode->hCost = heuristic(point, target);
    newNode->fCost = newNode->gCost + newNode->hCost;
    newNode->parent = parent;
    return newNode;
}

bool isValid(Point point) {
    return (point.x >= 0 && point.x < HEIGHT && point.y >= 0 && point.y < WIDTH && 
            grid[point.x][point.y] != OBSTACLE);
}

void printPath(Node* node) {
    while (node) {
        if (grid[node->point.x][node->point.y] != START &&
            grid[node->point.x][node->point.y] != TARGET) {
            grid[node->point.x][node->point.y] = PATH;
        }
        node = node->parent;
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void aStarPathfinding(Point start, Point target) {
    Node* openList[100] = {NULL}; // Array representing the open list
    int openListCount = 0; // Count of nodes in open list
    Node* closedList[100] = {NULL}; // Array representing the closed list
    int closedListCount = 0; // Count of nodes in closed list

    openList[openListCount++] = createNode(start, NULL); // Add start node to the open list

    while (openListCount > 0) {
        // Find the node with the lowest fCost
        Node* current = openList[0];
        int currentIndex = 0;
        for (int i = 1; i < openListCount; i++) {
            if (openList[i]->fCost < current->fCost) {
                current = openList[i];
                currentIndex = i;
            }
        }

        // Remove current from open list
        for (int i = currentIndex; i < openListCount - 1; i++)
            openList[i] = openList[i + 1];
        openListCount--;

        // If current is the target, we are done
        if (current->point.x == target.x && current->point.y == target.y) {
            printPath(current);
            printGrid();
            return;
        }

        // Add current to closed list
        closedList[closedListCount++] = current;

        // Explore neighbors
        Point neighbors[] = {
            {current->point.x - 1, current->point.y}, // Up
            {current->point.x + 1, current->point.y}, // Down
            {current->point.x, current->point.y - 1}, // Left
            {current->point.x, current->point.y + 1}  // Right
        };

        for (int i = 0; i < 4; i++) {
            Point neighborPoint = neighbors[i];
            if (!isValid(neighborPoint)) continue;
            
            // Check if neighbor is in closed list
            bool inClosedList = false;
            for (int j = 0; j < closedListCount; j++) {
                if (closedList[j]->point.x == neighborPoint.x && closedList[j]->point.y == neighborPoint.y) {
                    inClosedList = true;
                    break;
                }
            }
            if (inClosedList) continue;

            // Create neighbor node
            Node* neighborNode = createNode(neighborPoint, current);

            // Check if neighbor is already in open list
            bool inOpenList = false;
            for (int j = 0; j < openListCount; j++) {
                if (openList[j]->point.x == neighborNode->point.x && openList[j]->point.y == neighborNode->point.y) {
                    // Check if this path is better
                    if (neighborNode->gCost < openList[j]->gCost) {
                        openList[j]->gCost = neighborNode->gCost;
                        openList[j]->fCost = openList[j]->gCost + openList[j]->hCost;
                        openList[j]->parent = current;
                    }
                    inOpenList = true;
                    break;
                }
            }
            if (!inOpenList) {
                openList[openListCount++] = neighborNode; // Add to open list
            } else {
                free(neighborNode); // Free memory if not added
            }
        }
    }

    printf("No path found!\n");
}

int main() {
    grid[start.x][start.y] = START; // Mark start on the grid
    grid[target.x][target.y] = TARGET; // Mark target on the grid
    printf("Initial Grid:\n");
    printGrid();
    
    aStarPathfinding(start, target);
    
    return 0;
}