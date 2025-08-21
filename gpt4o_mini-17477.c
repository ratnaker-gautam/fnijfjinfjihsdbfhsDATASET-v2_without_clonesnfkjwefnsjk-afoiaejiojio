//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int g; // Cost from start to node
    int h; // Heuristic cost to goal
    int f; // Total cost
    struct Node* parent;
} Node;

Node* createNode(int x, int y, int g, int h, Node* parent) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->point.x = x;
    newNode->point.y = y;
    newNode->g = g;
    newNode->h = h;
    newNode->f = g + h;
    newNode->parent = parent;
    return newNode;
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

bool isWalkable(char grid[HEIGHT][WIDTH], int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != 'X');
}

void printGrid(char grid[HEIGHT][WIDTH], Point start, Point end) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == start.x && y == start.y) {
                printf("S ");
            } else if (x == end.x && y == end.y) {
                printf("D ");
            } else {
                printf("%c ", grid[y][x]);
            }
        }
        printf("\n");
    }
}

void freeNodeList(Node** nodes, int count) {
    for (int i = 0; i < count; i++) {
        free(nodes[i]);
    }
    free(nodes);
}

void pathfinding(char grid[HEIGHT][WIDTH], Point start, Point end) {
    Node** openSet = malloc(sizeof(Node*) * WIDTH * HEIGHT);
    int openSetCount = 0;

    Node* startNode = createNode(start.x, start.y, 0, heuristic(start, end), NULL);
    openSet[openSetCount++] = startNode;

    while (openSetCount > 0) {
        Node* currentNode = openSet[0];
        int currentIndex = 0;

        for (int i = 1; i < openSetCount; i++) {
            if (openSet[i]->f < currentNode->f) {
                currentNode = openSet[i];
                currentIndex = i;
            }
        }

        // Remove the current node from the open set
        openSet[currentIndex] = openSet[--openSetCount];

        // If we've reached the destination
        if (currentNode->point.x == end.x && currentNode->point.y == end.y) {
            printf("Path found:\n");
            Node* pathNode = currentNode;
            while (pathNode) {
                printf("(%d, %d) ", pathNode->point.x, pathNode->point.y);
                pathNode = pathNode->parent;
            }
            printf("\n");
            freeNodeList(openSet, openSetCount);
            return;
        }

        // Check neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((abs(dx) + abs(dy) != 1)) continue; // Only orthogonal neighbors

                int neighborX = currentNode->point.x + dx;
                int neighborY = currentNode->point.y + dy;

                if (!isWalkable(grid, neighborX, neighborY)) continue;

                Node* neighborNode = createNode(neighborX, neighborY, currentNode->g + 1, heuristic((Point){neighborX, neighborY}, end), currentNode);

                // Check if this path is the best one
                bool isInOpenSet = false;
                for (int i = 0; i < openSetCount; i++) {
                    if (openSet[i]->point.x == neighborX && openSet[i]->point.y == neighborY && openSet[i]->f <= neighborNode->f) {
                        isInOpenSet = true;
                        free(neighborNode);
                        break;
                    }
                }

                if (!isInOpenSet) {
                    openSet[openSetCount++] = neighborNode;
                } else {
                    free(neighborNode);
                }
            }
        }
    }

    printf("No path found!\n");
    freeNodeList(openSet, openSetCount);
}

int main() {
    char grid[HEIGHT][WIDTH] = {
        {' ', ' ', ' ', 'X', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', 'X', ' ', 'X', ' ', 'X', ' ', 'X', 'X', ' '},
        {' ', 'X', ' ', ' ', ' ', ' ', ' ', ' ', 'X', ' '},
        {' ', 'X', 'X', 'X', 'X', 'X', 'X', ' ', 'X', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X', ' '},
        {'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X', ' ', ' '},
        {' ', 'X', ' ', ' ', ' ', ' ', ' ', ' ', 'X', ' '},
    };

    Point start = {0, 0};
    Point end = {9, 9};

    printf("City Grid:\n");
    printGrid(grid, start, end);
    pathfinding(grid, start, end);

    return 0;
}