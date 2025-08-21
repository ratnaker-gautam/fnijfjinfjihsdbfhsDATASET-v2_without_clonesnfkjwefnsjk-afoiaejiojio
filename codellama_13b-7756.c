//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GRID_SIZE 100
#define INFINITY 10000000

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    int cost;
    Coordinate parent;
} Node;

void printGrid(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE]) {
    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void dijkstra(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE], int startX, int startY, int endX, int endY) {
    int distance[MAX_GRID_SIZE][MAX_GRID_SIZE];
    int previous[MAX_GRID_SIZE][MAX_GRID_SIZE];

    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            distance[i][j] = INFINITY;
            previous[i][j] = -1;
        }
    }

    distance[startX][startY] = 0;

    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        int currentX = -1;
        int currentY = -1;
        int minDistance = INFINITY;

        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            for (int k = 0; k < MAX_GRID_SIZE; k++) {
                if (distance[j][k] < minDistance && distance[j][k] != INFINITY) {
                    minDistance = distance[j][k];
                    currentX = j;
                    currentY = k;
                }
            }
        }

        if (currentX == -1 && currentY == -1) {
            break;
        }

        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            for (int k = 0; k < MAX_GRID_SIZE; k++) {
                if (grid[j][k] != 0) {
                    int newDistance = distance[currentX][currentY] + grid[j][k];
                    if (newDistance < distance[j][k]) {
                        distance[j][k] = newDistance;
                        previous[j][k] = currentX * MAX_GRID_SIZE + currentY;
                    }
                }
            }
        }
    }

    int currentX = endX;
    int currentY = endY;
    while (previous[currentX][currentY] != -1) {
        printf("(%d, %d) ", currentX, currentY);
        currentX = previous[currentX][currentY] / MAX_GRID_SIZE;
        currentY = previous[currentX][currentY] % MAX_GRID_SIZE;
    }
    printf("(%d, %d)", currentX, currentY);
}

int main() {
    int grid[MAX_GRID_SIZE][MAX_GRID_SIZE] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    dijkstra(grid, 0, 0, 7, 7);

    return 0;
}