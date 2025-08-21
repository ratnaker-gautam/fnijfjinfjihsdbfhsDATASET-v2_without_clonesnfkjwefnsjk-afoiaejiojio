//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '#'
#define FREE '.'
#define START 'S'
#define GOAL 'G'

// Node structure for the grid
typedef struct Node {
    int x, y;
    int gCost; // Cost from start
    int hCost; // Heuristic cost to goal
    int fCost; // Total cost
    struct Node *parent;
} Node;

// Grid representation
char grid[HEIGHT][WIDTH];

// Function to initialize the grid with obstacles
void initializeGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = FREE;
        }
    }

    // Adding obstacles
    grid[1][1] = OBSTACLE;
    grid[1][2] = OBSTACLE;
    grid[2][4] = OBSTACLE;
    grid[3][3] = OBSTACLE;
    grid[4][1] = OBSTACLE;
    grid[5][1] = OBSTACLE;
    grid[5][8] = OBSTACLE;
    grid[6][7] = OBSTACLE;
    grid[7][3] = OBSTACLE;
    
    // Setting start and goal
    grid[0][0] = START;
    grid[HEIGHT - 1][WIDTH - 1] = GOAL;
}

// Heuristic function (Manhattan distance)
int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Function to print the grid
void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Comparison function for sorting nodes based on fCost
int compareNodes(const void *a, const void *b) {
    Node *nodeA = (Node *)a;
    Node *nodeB = (Node *)b;
    return (nodeA->fCost - nodeB->fCost);
}

// A* Pathfinding algorithm
bool aStar(int startX, int startY, int goalX, int goalY) {
    Node openList[100];
    Node closedList[100];
    int openCount = 0, closedCount = 0;

    Node startNode = {startX, startY, 0, heuristic(startX, startY, goalX, goalY), 0, NULL};
    startNode.fCost = startNode.gCost + startNode.hCost;
    openList[openCount++] = startNode;

    while (openCount > 0) {
        qsort(openList, openCount, sizeof(Node), compareNodes);

        Node current = openList[0];
        openCount--;
        for (int i = 0; i < openCount; i++) {
            openList[i] = openList[i + 1];
        }

        if (current.x == goalX && current.y == goalY) {
            while (current.parent != NULL) {
                grid[current.y][current.x] = 'o'; // Marking the path
                current = *current.parent;
            }
            return true;
        }

        closedList[closedCount++] = current;

        int dx[] = {0, 1, 0, -1}; // Movements in x
        int dy[] = {-1, 0, 1, 0}; // Movements in y

        for (int dir = 0; dir < 4; dir++) {
            int newX = current.x + dx[dir];
            int newY = current.y + dy[dir];

            if (newX < 0 || newY < 0 || newX >= WIDTH || newY >= HEIGHT)
                continue;

            if (grid[newY][newX] == OBSTACLE || grid[newY][newX] == START)
                continue;

            bool inClosed = false;
            for (int j = 0; j < closedCount; j++) {
                if (closedList[j].x == newX && closedList[j].y == newY) {
                    inClosed = true;
                    break;
                }
            }
            if (inClosed)
                continue;

            Node neighbor = {newX, newY, current.gCost + 1, heuristic(newX, newY, goalX, goalY), 0, NULL};
            neighbor.fCost = neighbor.gCost + neighbor.hCost;

            bool inOpen = false;
            for (int j = 0; j < openCount; j++) {
                if (openList[j].x == newX && openList[j].y == newY) {
                    inOpen = true;
                    if (openList[j].gCost > neighbor.gCost) {
                        openList[j] = neighbor;
                    }
                    break;
                }
            }
            if (!inOpen) {
                neighbor.parent = malloc(sizeof(Node));
                *neighbor.parent = current;
                openList[openCount++] = neighbor;
            }
        }
    }
    return false; // Path not found
}

int main() {
    initializeGrid();
    printGrid();

    printf("\nFinding path...\n");
    if (aStar(0, 0, WIDTH - 1, HEIGHT - 1)) {
        printf("Path found:\n");
        printGrid();
    } else {
        printf("No path found.\n");
    }

    return 0;
}