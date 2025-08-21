//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAX_SIZE 100
#define INF 999999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int g, h, f;
    struct Node* parent;
} Node;

typedef struct {
    Node* nodes[MAX_SIZE];
    int size;
} NodeList;

typedef struct {
    int width, height;
    int grid[MAX_SIZE][MAX_SIZE];
} Grid;

void initGrid(Grid* grid, int width, int height) {
    grid->width = width;
    grid->height = height;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            grid->grid[i][j] = 0; // 0 means walkable
        }
    }
}

void setObstacle(Grid* grid, int x, int y) {
    if (x >= 0 && x < grid->width && y >= 0 && y < grid->height) {
        grid->grid[y][x] = 1; // 1 means obstacle
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

Node* createNode(Point pos, Node* parent) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->pos = pos;
    node->g = 0;
    node->h = 0;
    node->f = 0;
    node->parent = parent;
    return node;
}

void addNode(NodeList* list, Node* node) {
    list->nodes[list->size++] = node;
}

bool inList(NodeList* list, Point pos) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i]->pos.x == pos.x && list->nodes[i]->pos.y == pos.y) {
            return true;
        }
    }
    return false;
}

void removeNode(NodeList* list, Point pos) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i]->pos.x == pos.x && list->nodes[i]->pos.y == pos.y) {
            free(list->nodes[i]);
            list->nodes[i] = list->nodes[list->size - 1];
            list->size--;
            return;
        }
    }
}

Node* lowestF(NodeList* list) {
    Node* lowest = list->nodes[0];
    for (int i = 1; i < list->size; i++) {
        if (list->nodes[i]->f < lowest->f) {
            lowest = list->nodes[i];
        }
    }
    return lowest;
}

void backtrack(Node* node) {
    while (node != NULL) {
        printf("(%d, %d) ", node->pos.x, node->pos.y);
        node = node->parent;
    }
    printf("\n");
}

void astar(Grid* grid, Point start, Point end) {
    NodeList openList = { .size = 0 };
    NodeList closedList = { .size = 0 };

    Node* startNode = createNode(start, NULL);
    startNode->g = 0;
    startNode->h = heuristic(start, end);
    startNode->f = startNode->h;
    addNode(&openList, startNode);

    while (openList.size > 0) {
        Node* currentNode = lowestF(&openList);
        if (currentNode->pos.x == end.x && currentNode->pos.y == end.y) {
            printf("Path found: ");
            backtrack(currentNode);
            return;
        }

        removeNode(&openList, currentNode->pos);
        addNode(&closedList, currentNode);

        Point neighbors[4] = {
            {currentNode->pos.x, currentNode->pos.y - 1}, // up
            {currentNode->pos.x, currentNode->pos.y + 1}, // down
            {currentNode->pos.x - 1, currentNode->pos.y}, // left
            {currentNode->pos.x + 1, currentNode->pos.y}  // right
        };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            if (neighbor.x < 0 || neighbor.x >= grid->width || 
                neighbor.y < 0 || neighbor.y >= grid->height || 
                grid->grid[neighbor.y][neighbor.x] == 1 ||
                inList(&closedList, neighbor)) {
                continue;
            }

            int gScore = currentNode->g + 1;
            Node* neighborNode = createNode(neighbor, currentNode);
            if (!inList(&openList, neighbor)) {
                neighborNode->g = gScore;
                neighborNode->h = heuristic(neighbor, end);
                neighborNode->f = neighborNode->g + neighborNode->h;
                addNode(&openList, neighborNode);
            } else {
                if (gScore < neighborNode->g) {
                    neighborNode->g = gScore;
                    neighborNode->h = heuristic(neighbor, end);
                    neighborNode->f = neighborNode->g + neighborNode->h;
                }
                free(neighborNode);
            }
        }
    }

    printf("No path found\n");
}

int main() {
    Grid grid;
    initGrid(&grid, 10, 10);
    
    // Set obstacles as needed
    setObstacle(&grid, 2, 2);
    setObstacle(&grid, 2, 3);
    setObstacle(&grid, 2, 4);

    Point start = {0, 0};
    Point end = {7, 7};

    astar(&grid, start, end);

    return 0;
}