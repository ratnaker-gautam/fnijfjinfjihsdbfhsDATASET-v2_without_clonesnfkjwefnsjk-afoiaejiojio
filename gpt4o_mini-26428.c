//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point* path;
    int size;
    int capacity;
} Path;

typedef struct {
    Point position;
    Point parent;
    int f, g, h;
} Node;

Node* createNode(Point position, Point parent, int g, int h);
int calculateH(Point a, Point b);
Path* findPath(int grid[MAX][MAX], Point start, Point goal, int rows, int cols);
void addNodeToOpenList(Node** openList, int* openListSize, Node* newNode);
bool isInList(Node* list, int listSize, Point position);
void reconstructPath(Path* path, Node* nodes, Point current);
void printGrid(int grid[MAX][MAX], int rows, int cols, Path* path);

int main() {
    int rows, cols;
    printf("Enter grid size (rows cols): ");
    scanf("%d %d", &rows, &cols);
    
    int grid[MAX][MAX] = {0};
    printf("Enter the grid (0 for free space, 1 for obstacle, use -1 for end of input):\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int val;
            scanf("%d", &val);
            if (val == -1) {
                break;
            }
            grid[i][j] = val;
        }
    }

    Point start, goal;
    printf("Enter start point (x y): ");
    scanf("%d %d", &start.x, &start.y);
    printf("Enter goal point (x y): ");
    scanf("%d %d", &goal.x, &goal.y);

    Path* path = findPath(grid, start, goal, rows, cols);
    printGrid(grid, rows, cols, path);

    // Clean up
    free(path->path);
    free(path);
    return 0;
}

Node* createNode(Point position, Point parent, int g, int h) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->position = position;
    newNode->parent = parent;
    newNode->g = g;
    newNode->h = h;
    newNode->f = g + h;
    return newNode;
}

int calculateH(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

Path* findPath(int grid[MAX][MAX], Point start, Point goal, int rows, int cols) {
    Node* openList = NULL;
    Node* closedList = NULL;
    int openListSize = 0, closedListSize = 0;

    addNodeToOpenList(&openList, &openListSize, createNode(start, (Point){-1,-1}, 0, calculateH(start, goal)));

    while (openListSize > 0) {
        int lowestIndex = 0;
        for (int i = 1; i < openListSize; i++) {
            if (openList[i].f < openList[lowestIndex].f) {
                lowestIndex = i;
            }
        }

        Node current = openList[lowestIndex];

        if (current.position.x == goal.x && current.position.y == goal.y) {
            Path* path = (Path*)malloc(sizeof(Path));
            path->size = 0;
            path->capacity = 10;
            path->path = (Point*)malloc(path->capacity * sizeof(Point));
            reconstructPath(path, openList, current.position);
            free(openList);
            return path;
        }

        // Move current to closed list
        closedList = (Node*)realloc(closedList, (closedListSize + 1) * sizeof(Node));
        closedList[closedListSize++] = current;

        // Remove from open list
        for (int i = lowestIndex; i < openListSize - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openListSize--;

        // Check neighboring nodes
        Point neighbors[4] = {
            {current.position.x + 1, current.position.y},
            {current.position.x - 1, current.position.y},
            {current.position.x, current.position.y + 1},
            {current.position.x, current.position.y - 1}
        };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            
            // Check boundaries
            if (neighbor.x < 0 || neighbor.x >= rows || neighbor.y < 0 || neighbor.y >= cols) {
                continue;
            }

            // Check if the cell is an obstacle or in closed list
            if (grid[neighbor.x][neighbor.y] == 1 || isInList(closedList, closedListSize, neighbor)) {
                continue;
            }

            int g = current.g + 1;
            int h = calculateH(neighbor, goal);

            if (isInList(openList, openListSize, neighbor)) {
                // If this path to neighbor is better, update it
                for (int j = 0; j < openListSize; j++) {
                    if (openList[j].position.x == neighbor.x && openList[j].position.y == neighbor.y) {
                        if (g < openList[j].g) {
                            openList[j].g = g;
                            openList[j].h = h;
                            openList[j].f = g + h;
                            openList[j].parent = current.position;
                        }
                        break;
                    }
                }
            } else {
                // Add new node to open list
                Node* newNode = createNode(neighbor, current.position, g, h);
                addNodeToOpenList(&openList, &openListSize, newNode);
            }
        }
    }

    free(openList);
    free(closedList);
    return NULL; // No path found
}

void addNodeToOpenList(Node** openList, int* openListSize, Node* newNode) {
    *openList = (Node*)realloc(*openList, (*openListSize + 1) * sizeof(Node));
    (*openList)[*openListSize] = *newNode;
    (*openListSize)++;
}

bool isInList(Node* list, int listSize, Point position) {
    for (int i = 0; i < listSize; i++) {
        if (list[i].position.x == position.x && list[i].position.y == position.y) {
            return true;
        }
    }
    return false;
}

void reconstructPath(Path* path, Node* nodes, Point current) {
    while (current.x != -1 && current.y != -1) {
        if (path->size >= path->capacity) {
            path->capacity *= 2;
            path->path = (Point*)realloc(path->path, path->capacity * sizeof(Point));
        }
        path->path[path->size++] = current;

        for (int i = 0; i < path->size; i++) {
            if (nodes[i].position.x == current.x && nodes[i].position.y == current.y) {
                current = nodes[i].parent;
                break;
            }
        }
    }
}

void printGrid(int grid[MAX][MAX], int rows, int cols, Path* path) {
    printf("\nPath if found:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            bool isInPath = false;
            for (int k = 0; k < path->size; k++) {
                if (path->path[k].x == i && path->path[k].y == j) {
                    isInPath = true;
                    break;
                }
            }
            if (isInPath) {
                printf("* ");
            } else {
                printf("%d ", grid[i][j]);
            }
        }
        printf("\n");
    }
}