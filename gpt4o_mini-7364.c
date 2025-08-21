//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define MAX_OBSTACLES 10
#define INF 999999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    float gCost; // Cost from start to this node
    float hCost; // Heuristic cost to goal
    float fCost; // Total cost
    struct Node* parent;
} Node;

Node* openList[WIDTH * HEIGHT];
Node* closedList[WIDTH * HEIGHT];
int openCount = 0;
int closedCount = 0;

char grid[HEIGHT][WIDTH];

// Function prototypes
float calculateH(Point start, Point goal);
bool isValid(Point p);
bool isObstacle(Point p);
void addNodeToOpenList(Node* node);
Node* getLowestFCostNode();
void reconstructPath(Node* current);
void pathfinding(Point start, Point goal);

int main() {
    // Initialize grid with open paths and obstacles
    memset(grid, ' ', sizeof(grid));
    
    // Randomly place obstacles
    for(int i = 0; i < MAX_OBSTACLES; i++) {
        Point obstacle = {rand() % WIDTH, rand() % HEIGHT};
        while (isObstacle(obstacle) || (obstacle.x == 0 && obstacle.y == 0) || (obstacle.x == WIDTH-1 && obstacle.y == HEIGHT-1)) {
            obstacle.x = rand() % WIDTH;
            obstacle.y = rand() % HEIGHT;
        }
        grid[obstacle.y][obstacle.x] = '#';
    }

    // Start and goal positions
    Point start = {0, 0};
    Point goal = {WIDTH - 1, HEIGHT - 1};

    // Print the grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }

    printf("Starting pathfinding...\n");
    pathfinding(start, goal);
    
    return 0;
}

float calculateH(Point start, Point goal) {
    return sqrt(pow(goal.x - start.x, 2) + pow(goal.y - start.y, 2));
}

bool isValid(Point p) {
    return (p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT);
}

bool isObstacle(Point p) {
    return grid[p.y][p.x] == '#';
}

void addNodeToOpenList(Node* node) {
    openList[openCount++] = node;
}

Node* getLowestFCostNode() {
    Node* lowest = NULL;
    for (int i = 0; i < openCount; i++) {
        if (lowest == NULL || openList[i]->fCost < lowest->fCost) {
            lowest = openList[i];
        }
    }
    return lowest;
}

void reconstructPath(Node* current) {
    while (current != NULL) {
        grid[current->point.y][current->point.x] = '*'; // Mark path
        current = current->parent;
    }
}

void pathfinding(Point start, Point goal) {
    Node startNode = {start, 0, calculateH(start, goal), 0, NULL};
    
    addNodeToOpenList(&startNode);

    while (openCount > 0) {
        Node* currentNode = getLowestFCostNode();

        if (currentNode->point.x == goal.x && currentNode->point.y == goal.y) {
            reconstructPath(currentNode);
            printf("Path found:\n");
            for (int y = 0; y < HEIGHT; y++) {
                for (int x = 0; x < WIDTH; x++) {
                    printf("%c", grid[y][x]);
                }
                printf("\n");
            }
            return;
        }

        // Move current node from open to closed list
        closedList[closedCount++] = currentNode;
        // Remove from open list
        for (int i = 0; i < openCount; i++) {
            if (openList[i] == currentNode) {
                openList[i] = openList[--openCount];
                break;
            }
        }

        // Check neighbors
        Point neighbors[4] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            Node* neighborNode = malloc(sizeof(Node));
            neighborNode->point.x = currentNode->point.x + neighbors[i].x;
            neighborNode->point.y = currentNode->point.y + neighbors[i].y;

            if (!isValid(neighborNode->point) || isObstacle(neighborNode->point)) {
                free(neighborNode);
                continue;
            }

            neighborNode->gCost = currentNode->gCost + 1;
            neighborNode->hCost = calculateH(neighborNode->point, goal);
            neighborNode->fCost = neighborNode->gCost + neighborNode->hCost;
            neighborNode->parent = currentNode;

            bool inClosedList = false;
            for (int j = 0; j < closedCount; j++) {
                if (closedList[j]->point.x == neighborNode->point.x &&
                    closedList[j]->point.y == neighborNode->point.y) {
                    inClosedList = true;
                    break;
                }
            }

            if (inClosedList) {
                free(neighborNode);
                continue;
            }

            addNodeToOpenList(neighborNode);
        }
    }

    printf("No path found to the destination.\n");
}