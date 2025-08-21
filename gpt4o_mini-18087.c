//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define GRID_SIZE 10
#define MAX_NODES (GRID_SIZE * GRID_SIZE)
#define INF 1000000

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int g; // Cost from start to current node
    int h; // Heuristic cost to goal
    int f; // Total cost
    int parent; // Index of the parent node in the open list
} Node;

char grid[GRID_SIZE][GRID_SIZE];
Node nodes[MAX_NODES];
int openList[MAX_NODES];
int closeList[MAX_NODES];
int openListSize = 0;
int closeListSize = 0;

void initializeGrid() {
    for(int i = 0; i < GRID_SIZE; i++) {
        for(int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = ' ';
        }
    }
    // Example of obstacles
    grid[2][2] = '#';
    grid[2][3] = '#';
    grid[3][2] = '#';
    grid[5][5] = '#';
}

// Heuristic function (Manhattan distance)
int heuristic(Point start, Point goal) {
    return abs(start.x - goal.x) + abs(start.y - goal.y);
}

// Check if a point is valid
bool isValid(Point point) {
    return point.x >= 0 && point.x < GRID_SIZE && point.y >= 0 && point.y < GRID_SIZE && grid[point.x][point.y] != '#';
}

// Add node to open list
void addToOpenList(int index) {
    openList[openListSize++] = index;
}

// Remove node from open list
void removeFromOpenList(int index) {
    for(int i = 0; i < openListSize; i++) {
        if(openList[i] == index) {
            openList[i] = openList[--openListSize];
            break;
        }
    }
}

// Find the node in open list with the lowest f
int findLowestFIndex() {
    int minIndex = -1;
    int minF = INF;
    for(int i = 0; i < openListSize; i++) {
        int index = openList[i];
        if(nodes[index].f < minF) {
            minF = nodes[index].f;
            minIndex = index;
        }
    }
    return minIndex;
}

// A* algorithm
bool aStar(Point start, Point goal) {
    Node startNode = {start, 0, heuristic(start, goal), 0, -1};
    startNode.f = startNode.g + startNode.h;
    nodes[0] = startNode;
    addToOpenList(0);
    
    while(openListSize > 0) {
        int currentIndex = findLowestFIndex();
        Node currentNode = nodes[currentIndex];
        
        if(currentNode.position.x == goal.x && currentNode.position.y == goal.y) {
            // Path found
            return true;
        }

        removeFromOpenList(currentIndex);
        closeList[closeListSize++] = currentIndex;

        Point directions[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for(int i = 0; i < 4; i++) {
            Point newPoint = {currentNode.position.x + directions[i].x, currentNode.position.y + directions[i].y};
            if(isValid(newPoint)) {
                // Create new node
                Node newNode;
                newNode.position = newPoint;
                newNode.g = currentNode.g + 1;
                newNode.h = heuristic(newPoint, goal);
                newNode.f = newNode.g + newNode.h;
                newNode.parent = currentIndex;

                // Check if the node is in the close list
                bool inCloseList = false;
                for(int j = 0; j < closeListSize; j++) {
                    if(closeList[j] == newNode.position.x * GRID_SIZE + newNode.position.y) {
                        inCloseList = true;
                        break;
                    }
                }
                // If not in close list, add to open list
                if(!inCloseList) {
                    // Check if node is in open list
                    bool inOpenList = false;
                    for(int j = 0; j < openListSize; j++) {
                        if(openList[j] == newNode.position.x * GRID_SIZE + newNode.position.y) {
                            inOpenList = true;
                            if(nodes[openList[j]].g > newNode.g) {
                                nodes[openList[j]] = newNode; // Update the node with the new lower g value
                            }
                            break;
                        }
                    }
                    if(!inOpenList) {
                        nodes[newNode.position.x * GRID_SIZE + newNode.position.y] = newNode;
                        addToOpenList(newNode.position.x * GRID_SIZE + newNode.position.y);
                    }
                }
            }
        }
    }
    return false; // No path found
}

// Retrieve and print the path
void printPath(Node nodes[], int index) {
    if(index == -1) return;
    printPath(nodes, nodes[index].parent);
    printf("-> (%d, %d) ", nodes[index].position.x, nodes[index].position.y);
}

int main() {
    initializeGrid();
    
    Point start = {0, 0};
    Point goal = {9, 9};
    
    if(aStar(start, goal)) {
        printf("Path found: ");
        printPath(nodes, (goal.x * GRID_SIZE + goal.y));
    } else {
        printf("No path found!\n");
    }
    return 0;
}