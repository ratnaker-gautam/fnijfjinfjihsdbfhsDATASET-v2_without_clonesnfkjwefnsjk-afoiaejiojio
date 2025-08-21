//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '#'
#define FREE ' '
#define START 'S'
#define END 'E'
#define PATH '*'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int g; // cost from the start to the current node
    int h; // heuristic cost from the current node to the end
    int f; // total cost
    struct Node* parent; // pointer to the parent node
} Node;

Node* openList[WIDTH * HEIGHT];
Node* closedList[WIDTH * HEIGHT];
int openCount = 0;
int closedCount = 0;

char grid[HEIGHT][WIDTH] = {
    {'S', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' '},
    {' ', '#', '#', '#', ' ', '#', ' ', '#', '#', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', '#', '#', '#', ' ', '#', '#', '#', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', 'E'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', '#', '#', '#', ' ', '#', '#', ' ', '#', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', '#', '#', ' ', '#', '#', '#', '#', '#', '#'},
};

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isValid(Point point) {
    return (point.x >= 0 && point.x < HEIGHT && point.y >= 0 && point.y < WIDTH && grid[point.x][point.y] != OBSTACLE);
}

bool isInList(Node** list, int count, Point point) {
    for (int i = 0; i < count; i++) {
        if (list[i]->point.x == point.x && list[i]->point.y == point.y) {
            return true;
        }
    }
    return false;
}

void addToOpenList(Node* node) {
    openList[openCount++] = node;
}

Node* getLowestFInOpenList() {
    Node* lowest = openList[0];
    for (int i = 1; i < openCount; i++) {
        if (openList[i]->f < lowest->f) {
            lowest = openList[i];
        }
    }
    return lowest;
}

void removeFromOpenList(Node* node) {
    for (int i = 0; i < openCount; i++) {
        if (openList[i] == node) {
            openList[i] = openList[--openCount];
            break;
        }
    }
}

void addToClosedList(Node* node) {
    closedList[closedCount++] = node;
}

bool findPath(Point start, Point end) {
    Node* startNode = (Node*) malloc(sizeof(Node));
    startNode->point = start;
    startNode->g = 0;
    startNode->h = heuristic(start, end);
    startNode->f = startNode->g + startNode->h;
    startNode->parent = NULL;

    addToOpenList(startNode);

    while (openCount > 0) {
        Node* currentNode = getLowestFInOpenList();

        if (currentNode->point.x == end.x && currentNode->point.y == end.y) {
            // Path found, backtrack
            Node* backtrack = currentNode;
            while (backtrack) {
                grid[backtrack->point.x][backtrack->point.y] = PATH;
                backtrack = backtrack->parent;
            }
            return true;
        }

        removeFromOpenList(currentNode);
        addToClosedList(currentNode);

        // Check neighbors (4 directions)
        Point neighbors[4] = {
            {currentNode->point.x - 1, currentNode->point.y},   // up
            {currentNode->point.x + 1, currentNode->point.y},   // down
            {currentNode->point.x, currentNode->point.y - 1},   // left
            {currentNode->point.x, currentNode->point.y + 1}    // right
        };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            if (isValid(neighbor) && !isInList(closedList, closedCount, neighbor)) {
                Node* neighborNode = (Node*) malloc(sizeof(Node));
                neighborNode->point = neighbor;
                neighborNode->g = currentNode->g + 1; // +1 for cost
                neighborNode->h = heuristic(neighbor, end);
                neighborNode->f = neighborNode->g + neighborNode->h;
                neighborNode->parent = currentNode;

                if (!isInList(openList, openCount, neighbor)) {
                    addToOpenList(neighborNode);
                } else {
                    // If neighbor already in open list and current node has a lower g value
                    for (int j = 0; j < openCount; j++) {
                        if (openList[j]->point.x == neighbor.x && openList[j]->point.y == neighbor.y) {
                            if (neighborNode->g < openList[j]->g) {
                                openList[j]->g = neighborNode->g;
                                openList[j]->f = openList[j]->g + openList[j]->h;
                                openList[j]->parent = currentNode;
                            }
                            free(neighborNode);
                            break;
                        }
                    }
                }
            }
        }
    }
    return false; // No path found
}

int main() {
    Point start = {0, 0}; // Start point (S)
    Point end = {4, 9};   // End point (E)

    printf("Initial Grid:\n");
    printGrid();

    if (findPath(start, end)) {
        printf("\nPath Found:\n");
    } else {
        printf("\nNo Path Found.\n");
    }
    
    printGrid();
    return 0;
}