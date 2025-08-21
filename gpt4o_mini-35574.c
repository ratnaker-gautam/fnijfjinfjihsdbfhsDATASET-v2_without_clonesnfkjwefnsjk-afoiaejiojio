//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define ROW 10
#define COL 10

#define MAX_NODES ROW * COL
#define INF 99999

typedef struct Node {
    int x;
    int y;
    int g;
    int h;
    int f;
    bool walkable;
    bool closed;
    struct Node* parent;
} Node;

Node grid[ROW][COL];
pthread_mutex_t mutex;

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

void init_grid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].g = INF;
            grid[i][j].h = 0;
            grid[i][j].f = INF;
            grid[i][j].walkable = true;
            grid[i][j].closed = false;
            grid[i][j].parent = NULL;
        }
    }
}

void set_obstacle(int x, int y) {
    if (x >= 0 && x < ROW && y >= 0 && y < COL) {
        grid[x][y].walkable = false;
    }
}

void print_path(Node* node) {
    if (node == NULL) return;
    print_path(node->parent);
    printf("-> (%d, %d) ", node->x, node->y);
}

bool a_star(int startX, int startY, int targetX, int targetY) {
    pthread_mutex_lock(&mutex);
    Node* openList[MAX_NODES];
    int openCount = 0;

    grid[startX][startY].g = 0;
    grid[startX][startY].h = heuristic(startX, startY, targetX, targetY);
    grid[startX][startY].f = grid[startX][startY].g + grid[startX][startY].h;
    openList[openCount++] = &grid[startX][startY];

    while (openCount > 0) {
        // Find node with the lowest f value
        Node* current = openList[0];
        int currentIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (openList[i]->f < current->f) {
                current = openList[i];
                currentIndex = i;
            }
        }

        // If reached target
        if (current->x == targetX && current->y == targetY) {
            printf("Path found: ");
            print_path(current);
            printf("\n");
            pthread_mutex_unlock(&mutex);
            return true;
        }

        // Remove current from open list
        openCount--;
        for (int i = currentIndex; i < openCount; i++) {
            openList[i] = openList[i + 1];
        }

        current->closed = true;

        // Loop through neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx + dy) == 1) { // Check orthogonally
                    int neighborX = current->x + dx;
                    int neighborY = current->y + dy;
                    
                    if (neighborX < 0 || neighborX >= ROW || neighborY < 0 || neighborY >= COL) {
                        continue; // Out of bounds
                    }

                    Node* neighbor = &grid[neighborX][neighborY];

                    if (!neighbor->walkable || neighbor->closed) {
                        continue; // Not walkable or already evaluated
                    }

                    int tentative_g = current->g + 1;

                    if (tentative_g < neighbor->g) {
                        neighbor->parent = current;
                        neighbor->g = tentative_g;
                        neighbor->h = heuristic(neighborX, neighborY, targetX, targetY);
                        neighbor->f = neighbor->g + neighbor->h;

                        // Add to open list if not already there
                        bool inOpenList = false;
                        for (int i = 0; i < openCount; i++) {
                            if (openList[i] == neighbor) {
                                inOpenList = true;
                                break;
                            }
                        }
                        if (!inOpenList) {
                            openList[openCount++] = neighbor;
                        }
                    }
                }
            }
        }
    }

    printf("No path found\n");
    pthread_mutex_unlock(&mutex);
    return false;
}

void* run_a_star(void* args) {
    int* positions = (int*)args;
    a_star(positions[0], positions[1], positions[2], positions[3]);
    free(args);
    return NULL;
}

int main() {
    pthread_mutex_init(&mutex, NULL);
    init_grid();

    // Set some obstacles
    set_obstacle(1, 1);
    set_obstacle(1, 2);
    set_obstacle(1, 3);
    set_obstacle(3, 3);
    set_obstacle(4, 3);
    set_obstacle(5, 3);

    pthread_t thread;
    int* startingPoints = malloc(4 * sizeof(int));
    startingPoints[0] = 0; // Start X
    startingPoints[1] = 0; // Start Y
    startingPoints[2] = 7; // Target X
    startingPoints[3] = 7; // Target Y

    pthread_create(&thread, NULL, run_a_star, startingPoints);
    pthread_join(thread, NULL);

    pthread_mutex_destroy(&mutex);
    return 0;
}