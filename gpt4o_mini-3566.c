//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_OPEN_LIST_SIZE 100
#define INF 999999

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    int gCost; // cost from start to this node
    int hCost; // heuristic cost to goal
    int fCost; // total cost
    struct Node *parent;
} Node;

Node *openList[MAX_OPEN_LIST_SIZE];
int openListSize = 0;
bool closedList[WIDTH][HEIGHT] = { false };
int grid[WIDTH][HEIGHT] = {0}; // 0: free, 1: obstacle

void initializeGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[j][i] = 0; // initialize as free
        }
    }
    // Create some obstacles
    grid[1][0] = grid[1][1] = grid[1][2] = 1;
    grid[3][3] = grid[3][4] = 1;
    grid[5][5] = grid[6][5] = grid[7][5] = 1;
    grid[4][7] = 1; 
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

bool isPointValid(Point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && grid[p.x][p.y] == 0;
}

Node *createNode(Point pos, Node *parent) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->pos = pos;
    node->gCost = parent ? parent->gCost + 1 : 0;
    node->hCost = heuristic(pos, (Point){WIDTH - 1, HEIGHT - 1});
    node->fCost = node->gCost + node->hCost;
    node->parent = parent;
    return node;
}

void addToOpenList(Node *node) {
    openList[openListSize++] = node;
}

Node *getLowestCostNode() {
    Node *lowest = NULL;

    for (int i = 0; i < openListSize; i++) {
        if (lowest == NULL || openList[i]->fCost < lowest->fCost) {
            lowest = openList[i];
        }
    }
    return lowest;
}

void removeFromOpenList(Node *node) {
    for (int i = 0; i < openListSize; i++) {
        if (openList[i] == node) {
            openList[i] = openList[--openListSize];
            return;
        }
    }
}

void aStar(Point start, Point goal) {
    addToOpenList(createNode(start, NULL));

    while (openListSize > 0) {
        Node *current = getLowestCostNode();
        removeFromOpenList(current);

        if (current->pos.x == goal.x && current->pos.y == goal.y) {
            // Reached the goal
            printf("Path found:\n");
            Node *temp = current;
            while (temp) {
                printf("(%d, %d) ", temp->pos.x, temp->pos.y);
                temp = temp->parent;
            }
            printf("\n");
            return;
        }

        closedList[current->pos.x][current->pos.y] = true;

        Point neighbors[4] = { {current->pos.x + 1, current->pos.y},
                                {current->pos.x - 1, current->pos.y},
                                {current->pos.x, current->pos.y + 1},
                                {current->pos.x, current->pos.y - 1} };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];

            if (!isPointValid(neighbor) || closedList[neighbor.x][neighbor.y]) {
                continue; // Ignore invalid point or already evaluated
            }

            Node *neighborNode = createNode(neighbor, current);
            addToOpenList(neighborNode);
        }
    }
    printf("No path found\n");
}

int main() {
    initializeGrid();

    Point start = {0, 0};
    Point goal = {8, 8};

    aStar(start, goal);

    // Free allocated nodes
    for (int i = 0; i < openListSize; i++) {
        free(openList[i]);
    }

    return 0;
}