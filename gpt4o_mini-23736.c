//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE 1
#define PATH 0
#define START 2
#define GOAL 3

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int gCost;  // Cost from start to current node
    int hCost;  // Heuristic cost to goal
    int fCost;  // Total cost
    struct Node* parent;
} Node;

int grid[HEIGHT][WIDTH] = {
    {0, 0, 1, 0, 0, 0, 1, 0, 0, 0}, 
    {0, 0, 1, 0, 1, 1, 1, 0, 1, 0}, 
    {0, 0, 1, 0, 0, 0, 0, 0, 0, 0}, 
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 0}, 
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0}, 
    {0, 1, 1, 1, 0, 0, 1, 1, 1, 1},
    {0, 1, 1, 0, 0, 0, 0, 0, 0, 0}, 
    {0, 0, 0, 1, 1, 1, 1, 1, 1, 0}, 
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 2}
};

Node* openList[WIDTH * HEIGHT]; // Open list
Node* closedList[WIDTH * HEIGHT]; // Closed list

int openListCount = 0;
int closedListCount = 0;

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool containsPoint(Node** list, int count, Point point) {
    for (int i = 0; i < count; i++) {
        if (list[i]->point.x == point.x && list[i]->point.y == point.y) {
            return true;
        }
    }
    return false;
}

void addToOpenList(Node* node) {
    openList[openListCount++] = node;
}

Node* getLowestFCostNode() {
    int lowestIndex = 0;
    for (int i = 1; i < openListCount; i++) {
        if (openList[i]->fCost < openList[lowestIndex]->fCost) {
            lowestIndex = i;
        }
    }
    return openList[lowestIndex];
}

void reconstructPath(Node* goalNode) {
    Node* current = goalNode;
    while (current != NULL) {
        grid[current->point.y][current->point.x] = PATH;
        current = current->parent;
    }
}

void aStarSearch(Point start, Point goal) {
    Node* startNode = malloc(sizeof(Node));
    startNode->point = start;
    startNode->gCost = 0;
    startNode->hCost = heuristic(start, goal);
    startNode->fCost = startNode->hCost;
    startNode->parent = NULL;

    addToOpenList(startNode);

    while (openListCount > 0) {
        Node* currentNode = getLowestFCostNode();

        if (currentNode->point.x == goal.x && currentNode->point.y == goal.y) {
            reconstructPath(currentNode);
            return;
        }

        openListCount--;
        closedList[closedListCount++] = currentNode;

        int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // right, down, left, up

        for (int i = 0; i < 4; i++) {
            Point neighbor = {currentNode->point.x + directions[i][0], currentNode->point.y + directions[i][1]};

            if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT || grid[neighbor.y][neighbor.x] == OBSTACLE || containsPoint(closedList, closedListCount, neighbor)) {
                continue; // Skip invalid neighbors
            }

            Node* neighborNode = malloc(sizeof(Node));
            neighborNode->point = neighbor;
            neighborNode->gCost = currentNode->gCost + 1;
            neighborNode->hCost = heuristic(neighbor, goal);
            neighborNode->fCost = neighborNode->gCost + neighborNode->hCost;
            neighborNode->parent = currentNode;

            if (!containsPoint(openList, openListCount, neighbor) || (neighborNode->gCost < currentNode->gCost)) {
                if (!containsPoint(openList, openListCount, neighbor)) {
                    addToOpenList(neighborNode);
                }
            } else {
                free(neighborNode); // already in the open list with a lower gCost
            }
        }
    }
    printf("No path found!\n");
}

void printGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == OBSTACLE) {
                printf("# ");
            } else if (grid[y][x] == PATH) {
                printf(". ");
            } else if (grid[y][x] == START) {
                printf("S ");
            } else if (grid[y][x] == GOAL) {
                printf("G ");
            }
        }
        printf("\n");
    }
}

int main() {
    Point start = {9, 9}; // Start point with "2"
    Point goal = {0, 0}; // Goal point with "3"

    grid[start.y][start.x] = START;
    grid[goal.y][goal.x] = GOAL;

    printf("Initial grid:\n");
    printGrid();
    printf("\nFinding path...\n");

    aStarSearch(start, goal);

    printf("\nFinal grid with path:\n");
    printGrid();

    return 0;
}