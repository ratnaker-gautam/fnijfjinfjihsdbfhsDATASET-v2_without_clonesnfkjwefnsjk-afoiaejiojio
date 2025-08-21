//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10

#define EMPTY ' '
#define OBSTACLE '#'
#define START 'S'
#define END 'E'
#define PATH '.'

typedef struct {
    int x, y;
} Point;

typedef struct Node {
    Point pos;
    float f, g, h;
    struct Node* parent;
} Node;

Node* createNode(Point pos, Node* parent, float g, float h) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->pos = pos;
    newNode->parent = parent;
    newNode->g = g; // Cost from start to current node
    newNode->h = h; // Estimated cost from current node to end
    newNode->f = g + h; // Total cost
    return newNode;
}

float heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

bool isValid(Point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT;
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void tracePath(Node* node, char grid[HEIGHT][WIDTH]) {
    while (node) {
        if (grid[node->pos.y][node->pos.x] == EMPTY || grid[node->pos.y][node->pos.x] == START) {
            grid[node->pos.y][node->pos.x] = PATH;
        }
        node = node->parent;
    }
}

bool pathfinding(Point start, Point end, char grid[HEIGHT][WIDTH]) {
    Node* openSet[WIDTH * HEIGHT] = { NULL };
    int openCount = 0;

    Node* startNode = createNode(start, NULL, 0, heuristic(start, end));
    openSet[openCount++] = startNode;

    Node* currentNode;

    while (openCount > 0) {
        // Find the node with the lowest f in the open set
        currentNode = openSet[0];
        int currentIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (openSet[i]->f < currentNode->f) {
                currentNode = openSet[i];
                currentIndex = i;
            }
        }

        // Remove from open set
        openSet[currentIndex] = openSet[--openCount];

        // Goal check
        if (currentNode->pos.x == end.x && currentNode->pos.y == end.y) {
            tracePath(currentNode, grid);
            free(currentNode);
            return true;
        }

        // Explore neighbors
        Point directions[4] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
        for (int i = 0; i < 4; i++) {
            Point neighbor = { currentNode->pos.x + directions[i].x, currentNode->pos.y + directions[i].y };

            // Check bounds and obstacles
            if (!isValid(neighbor) || grid[neighbor.y][neighbor.x] == OBSTACLE) {
                continue;
            }

            float gCost = currentNode->g + 1;
            float hCost = heuristic(neighbor, end);
            Node* neighborNode = createNode(neighbor, currentNode, gCost, hCost);

            // Add neighbor to open set
            openSet[openCount++] = neighborNode;
        }

        free(currentNode);
    }
    return false;
}

int main() {
    char grid[HEIGHT][WIDTH] = {
        {'.', '.', '.', '.', '.', '.', OBSTACLE, '.', '.', '.', '.'},
        {'.', OBSTACLE, OBSTACLE, '.', OBSTACLE, '.', OBSTACLE, '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.', OBSTACLE, '.'},
        {OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, '.', OBSTACLE, '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', OBSTACLE, '.', OBSTACLE, '.'},
        {OBSTACLE, OBSTACLE, '.', OBSTACLE, '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
        {OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, '.', OBSTACLE, '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'}
    };

    Point start = {0, 0};
    Point end = {9, 9};
    grid[start.y][start.x] = START;
    grid[end.y][end.x] = END;

    printf("Initial grid:\n");
    printGrid(grid);

    if (pathfinding(start, end, grid)) {
        printf("Path found:\n");
    } else {
        printf("No path exists.\n");
    }

    printGrid(grid);
    return 0;
}