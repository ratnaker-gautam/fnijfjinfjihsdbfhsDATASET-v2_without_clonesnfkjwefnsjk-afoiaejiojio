//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 20
#define HEIGHT 20
#define INF 1e9

typedef struct {
    int x, y;
    float f, g, h;
    struct Node* parent;
} Node;

Node* createNode(int x, int y, Node* parent) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->f = node->g = node->h = INF;
    node->parent = parent;
    return node;
}

float heuristic(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

void printPath(Node* node) {
    if (node == NULL) return;
    printPath(node->parent);
    printf("-> (%d, %d) ", node->x, node->y);
}

bool isInside(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void aStar(int grid[WIDTH][HEIGHT], Node* start, Node* goal) {
    bool closedSet[WIDTH][HEIGHT] = {false};
    Node* openSet[WIDTH * HEIGHT]; 
    int openSetSize = 0;
    
    start->g = 0;
    start->h = heuristic(start->x, start->y, goal->x, goal->y);
    start->f = start->g + start->h;
    openSet[openSetSize++] = start;

    while (openSetSize > 0) {
        Node* current = openSet[0];
        
        for (int i = 1; i < openSetSize; i++) {
            if (openSet[i]->f < current->f) {
                current = openSet[i];
            }
        }

        if (current->x == goal->x && current->y == goal->y) {
            printf("Path found: ");
            printPath(current);
            printf("\n");
            return;
        }

        // Remove current from openSet
        for (int i = 0; i < openSetSize; i++) {
            if (openSet[i] == current) {
                openSet[i] = openSet[--openSetSize];
                break;
            }
        }

        closedSet[current->x][current->y] = true;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) == abs(dy)) continue;  // skip diagonals

                int newX = current->x + dx;
                int newY = current->y + dy;

                if (!isInside(newX, newY) || closedSet[newX][newY] || grid[newX][newY] == 1) {
                    continue; // ignore if out of bounds, in closed set or obstacle
                }

                Node* neighbor = createNode(newX, newY, current);

                float tentativeG = current->g + heuristic(current->x, current->y, neighbor->x, neighbor->y);
                if (tentativeG < neighbor->g) {
                    neighbor->g = tentativeG;
                    neighbor->h = heuristic(neighbor->x, neighbor->y, goal->x, goal->y);
                    neighbor->f = neighbor->g + neighbor->h;

                    bool inOpenSet = false;
                    for (int i = 0; i < openSetSize; i++) {
                        if (openSet[i]->x == neighbor->x && openSet[i]->y == neighbor->y) {
                            inOpenSet = true;
                            break;
                        }
                    }

                    if (!inOpenSet) {
                        openSet[openSetSize++] = neighbor;
                    }
                }
            }
        }
    }
    printf("No path found!\n");
}

int main() {
    int grid[WIDTH][HEIGHT] = {0};

    // Add obstacles
    for (int i = 0; i < WIDTH; i++) {
        grid[i][10] = 1; // Vertical obstacle
    }

    Node* start = createNode(0, 0, NULL);
    Node* goal = createNode(19, 19, NULL);

    aStar(grid, start, goal);

    free(start);
    free(goal);
    return 0;
}