//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NODE_COUNT (WIDTH * HEIGHT)

typedef struct {
    int x;
    int y;
} Node;

Node grid[NODE_COUNT];
int openList[NODE_COUNT];
int closedList[NODE_COUNT];

void initializeGrid() {
    for (int i = 0; i < NODE_COUNT; ++i) {
        grid[i].x = rand() % WIDTH;
        grid[i].y = rand() % HEIGHT;
    }
}

void printGrid() {
    for (int i = 0; i < NODE_COUNT; ++i) {
        if (grid[i].x == 0 && grid[i].y == 0) {
            printf("S");
        } else if (grid[i].x == WIDTH - 1 && grid[i].y == HEIGHT - 1) {
            printf("E");
        } else {
            printf("#");
        }
    }
}

int heuristic(Node a, Node b) {
    int dx = abs(a.x - b.x);
    int dy = abs(a.y - b.y);
    return dx + dy;
}

void aStarSearch(Node start, Node end) {
    int startIndex = getNodeIndex(start);
    int endIndex = getNodeIndex(end);

    for (int i = 0; i < NODE_COUNT; ++i) {
        openList[i] = -1;
        closedList[i] = -1;
    }

    openList[startIndex] = 0;

    while (openList[endIndex] == -1) {
        int lowestF = 9999;
        int u = -1;

        for (int i = 0; i < NODE_COUNT; ++i) {
            if (openList[i]!= -1 && openList[i] < lowestF) {
                lowestF = openList[i];
                u = i;
            }
        }

        if (u == -1) {
            break;
        }

        for (int v = 0; v < NODE_COUNT; ++v) {
            if (isAdjacent(u, v) && closedList[v] == -1) {
                int newF = lowestF + heuristic(grid[v], end);

                if (newF < openList[v]) {
                    openList[v] = newF;
                    closedList[u] = v;
                }
            }
        }
    }

    printPath(endIndex);
}

void printPath(int endIndex) {
    if (closedList[endIndex] == -1) {
        return;
    }

    printPath(closedList[endIndex]);
    printf("%d ", endIndex);
}

int getNodeIndex(Node node) {
    return node.y * WIDTH + node.x;
}

int isAdjacent(int a, int b) {
    int dx = abs(grid[a].x - grid[b].x);
    int dy = abs(grid[a].y - grid[b].y);

    return dx <= 1 && dy <= 1;
}

int main() {
    srand(time(NULL));
    initializeGrid();
    printGrid();

    Node start = {0, 0};
    Node end = {WIDTH - 1, HEIGHT - 1};

    aStarSearch(start, end);

    return 0;
}