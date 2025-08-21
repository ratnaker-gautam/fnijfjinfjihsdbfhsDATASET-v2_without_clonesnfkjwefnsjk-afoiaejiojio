//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define GRID_SIZE 10
#define INF 999999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int g_cost;
    int h_cost;
    int f_cost;
    struct Node* parent;
} Node;

Node* openList[GRID_SIZE * GRID_SIZE];
int openListCount = 0;

int grid[GRID_SIZE][GRID_SIZE];
bool closedList[GRID_SIZE][GRID_SIZE];

void resetGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0; // 0 means walkable
        }
    }
}

void displayGrid() {
    printf("Grid state:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 0) {
                printf(". ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addToOpenList(Node* node) {
    openList[openListCount++] = node;
}

Node* removeFromOpenList() {
    Node* bestNode = NULL;
    for (int i = 0; i < openListCount; i++) {
        if (bestNode == NULL || openList[i]->f_cost < bestNode->f_cost) {
            bestNode = openList[i];
        }
    }
    if (bestNode) {
        for (int i = 0; i < openListCount; i++) {
            if (openList[i] == bestNode) {
                openList[i] = openList[--openListCount];
                break;
            }
        }
    }
    return bestNode;
}

bool isInClosedList(Point point) {
    return closedList[point.x][point.y];
}

bool isInOpenList(Point point) {
    for (int i = 0; i < openListCount; i++) {
        if (openList[i]->point.x == point.x && openList[i]->point.y == point.y) {
            return true;
        }
    }
    return false;
}

void addNeighbors(Node* currentNode, Point end) {
    Point directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int i = 0; i < 4; i++) {
        Point neighbor = {currentNode->point.x + directions[i].x, currentNode->point.y + directions[i].y};
        if (neighbor.x >= 0 && neighbor.x < GRID_SIZE && neighbor.y >= 0 && neighbor.y < GRID_SIZE && 
            !isInClosedList(neighbor) && grid[neighbor.x][neighbor.y] == 0) {
            Node* newNode = (Node*)malloc(sizeof(Node));
            newNode->point = neighbor;
            newNode->g_cost = currentNode->g_cost + 1;
            newNode->h_cost = heuristic(neighbor, end);
            newNode->f_cost = newNode->g_cost + newNode->h_cost;
            newNode->parent = currentNode;

            if (!isInOpenList(neighbor)) {
                addToOpenList(newNode);
            } else {
                for (int j = 0; j < openListCount; j++) {
                    if (openList[j]->point.x == neighbor.x && openList[j]->point.y == neighbor.y && 
                        openList[j]->g_cost > newNode->g_cost) {
                        openList[j] = newNode;
                    }
                }
            }
        }
    }
}

void findPath(Point start, Point end) {
    Node* startNode = (Node*)malloc(sizeof(Node));
    startNode->point = start;
    startNode->g_cost = 0;
    startNode->h_cost = heuristic(start, end);
    startNode->f_cost = startNode->g_cost + startNode->h_cost;
    startNode->parent = NULL;

    addToOpenList(startNode);

    while (openListCount > 0) {
        Node* currentNode = removeFromOpenList();
        if (currentNode->point.x == end.x && currentNode->point.y == end.y) {
            printf("Path found: ");
            Node* temp = currentNode;
            while (temp) {
                printf("(%d,%d) ", temp->point.x, temp->point.y);
                temp = temp->parent;
            }
            printf("\n");
            return;
        }

        closedList[currentNode->point.x][currentNode->point.y] = true;
        addNeighbors(currentNode, end);
    }
    printf("No path found\n");
}

int main() {
    resetGrid();

    int startX, startY, endX, endY;
    printf("Enter start coordinates (x y): ");
    scanf("%d %d", &startX, &startY);
    printf("Enter end coordinates (x y): ");
    scanf("%d %d", &endX, &endY);

    int obstacles;
    printf("Enter number of obstacles: ");
    scanf("%d", &obstacles);

    for (int i = 0; i < obstacles; i++) {
        int obsX, obsY;
        printf("Enter obstacle coordinates (x y): ");
        scanf("%d %d", &obsX, &obsY);
        grid[obsX][obsY] = 1; // 1 means obstacle
    }

    displayGrid();
    Point start = {startX, startY};
    Point end = {endX, endY};

    findPath(start, end);

    return 0;
}