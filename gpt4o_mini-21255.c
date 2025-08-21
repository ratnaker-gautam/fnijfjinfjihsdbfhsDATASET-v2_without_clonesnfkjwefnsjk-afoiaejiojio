//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define GRID_SIZE 10
#define OBSTACLE 'X'
#define PATH '.'
#define EMPTY ' '
#define START 'S'
#define END 'E'
#define MAX_NODES (GRID_SIZE * GRID_SIZE)

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int g_cost;  // Cost from start to current node
    int h_cost;  // Heuristic cost to goal
    int f_cost;  // Total cost
    struct Node* parent;
} Node;

char grid[GRID_SIZE][GRID_SIZE];
Node* openList[MAX_NODES];
Node* closedList[MAX_NODES];
int openListSize = 0;
int closedListSize = 0;

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isPointInsideGrid(Point point) {
    return point.x >= 0 && point.x < GRID_SIZE && point.y >= 0 && point.y < GRID_SIZE;
}

bool isWalkable(Point point) {
    return grid[point.x][point.y] != OBSTACLE;
}

void addToOpenList(Node* node) {
    openList[openListSize++] = node;
}

bool isInOpenList(Point point) {
    for (int i = 0; i < openListSize; i++) {
        if (openList[i]->point.x == point.x && openList[i]->point.y == point.y) {
            return true;
        }
    }
    return false;
}

bool isInClosedList(Point point) {
    for (int i = 0; i < closedListSize; i++) {
        if (closedList[i]->point.x == point.x && closedList[i]->point.y == point.y) {
            return true;
        }
    }
    return false;
}

Node* createNode(Point point, Node* parent, Point end) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->point = point;
    node->parent = parent;
    node->g_cost = parent ? parent->g_cost + 1 : 0;
    node->h_cost = heuristic(point, end);
    node->f_cost = node->g_cost + node->h_cost;
    return node;
}

void reconstructPath(Node* endNode) {
    Node* current = endNode;
    while (current) {
        grid[current->point.x][current->point.y] = PATH;
        current = current->parent;
    }
}

void findPath(Point start, Point end) {
    Node* startNode = createNode(start, NULL, end);
    addToOpenList(startNode);

    while (openListSize > 0) {
        // Sort openList by f_cost
        for (int i = 0; i < openListSize - 1; i++) {
            for (int j = 0; j < openListSize - i - 1; j++) {
                if (openList[j]->f_cost > openList[j + 1]->f_cost) {
                    Node* temp = openList[j];
                    openList[j] = openList[j + 1];
                    openList[j + 1] = temp;
                }
            }
        }

        Node* currentNode = openList[0];

        // Check if we have reached the end
        if (currentNode->point.x == end.x && currentNode->point.y == end.y) {
            reconstructPath(currentNode);
            return;
        }

        // Move currentNode to closedList
        closedList[closedListSize++] = currentNode;
        memmove(openList, openList + 1, --openListSize * sizeof(Node*));
        
        // Define possible movements (4 cardinal directions)
        Point directions[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        
        for (int i = 0; i < 4; i++) {
            Point neighbor = {currentNode->point.x + directions[i].x, currentNode->point.y + directions[i].y};

            if (!isPointInsideGrid(neighbor) || !isWalkable(neighbor) || isInClosedList(neighbor)) {
                continue;
            }

            Node* neighborNode = createNode(neighbor, currentNode, end);

            if (!isInOpenList(neighbor)) {
                addToOpenList(neighborNode);
            } else {
                // If neighbor is already in open list, check for better path
                for (int j = 0; j < openListSize; j++) {
                    if (openList[j]->point.x == neighborNode->point.x && openList[j]->point.y == neighborNode->point.y) {
                        if (neighborNode->g_cost < openList[j]->g_cost) {
                            openList[j]->g_cost = neighborNode->g_cost;
                            openList[j]->parent = currentNode;
                        }
                        free(neighborNode); // No need for an additional node
                        break;
                    }
                }
            }
        }
    }
    printf("No path found!\n");
}

void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    // Define the grid environment
    memset(grid, EMPTY, sizeof(grid));
    grid[1][1] = OBSTACLE;
    grid[1][2] = OBSTACLE;
    grid[2][2] = OBSTACLE;
    grid[4][4] = OBSTACLE;
    grid[5][4] = OBSTACLE;
    grid[5][5] = OBSTACLE;
    grid[6][5] = OBSTACLE;

    Point start = {0, 0}; // Starting point
    Point end = {9, 9}; // Ending point
    grid[start.x][start.y] = START;
    grid[end.x][end.y] = END;

    printf("Initial Grid:\n");
    printGrid();
    
    findPath(start, end);
    
    printf("Grid After Pathfinding:\n");
    printGrid();

    return 0;
}