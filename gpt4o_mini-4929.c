//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define GRID_SIZE 10
#define MAX_THREADS 4
#define INF 9999

typedef struct {
    int startX, startY;
    int endX, endY;
    int grid[GRID_SIZE][GRID_SIZE];
    int thread_id;
    int distance[GRID_SIZE][GRID_SIZE];
} PathfindingArgs;

void *dijkstra(void *args) {
    PathfindingArgs *pathArgs = (PathfindingArgs *)args;
    int x, y, i, j;
    int visited[GRID_SIZE][GRID_SIZE] = {0};
    int shortestDist;

    // Initialize distances
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            pathArgs->distance[i][j] = INF;
        }
    }
    
    // Starting point's distance is 0
    pathArgs->distance[pathArgs->startX][pathArgs->startY] = 0;

    for (int count = 0; count < GRID_SIZE * GRID_SIZE; count++) {
        shortestDist = INF;

        // Pick the minimum distance vertex
        for (i = 0; i < GRID_SIZE; i++) {
            for (j = 0; j < GRID_SIZE; j++) {
                if (!visited[i][j] && pathArgs->distance[i][j] < shortestDist) {
                    shortestDist = pathArgs->distance[i][j];
                    x = i;
                    y = j;
                }
            }
        }

        visited[x][y] = 1;

        // Update distance value of the adjacent vertices
        for (i = -1; i <= 1; i++) {
            for (j = -1; j <= 1; j++) {
                if ((i == 0 || j == 0) && !(i == 0 && j == 0)) {  // Only consider vertical and horizontal movements
                    int adjX = x + i;
                    int adjY = y + j;

                    if (adjX >= 0 && adjX < GRID_SIZE && adjY >= 0 && adjY < GRID_SIZE && !visited[adjX][adjY]) {
                        if (pathArgs->grid[adjX][adjY] && 
                            pathArgs->distance[x][y] != INF && 
                            pathArgs->distance[x][y] + pathArgs->grid[adjX][adjY] < pathArgs->distance[adjX][adjY]) {
                            pathArgs->distance[adjX][adjY] = pathArgs->distance[x][y] + pathArgs->grid[adjX][adjY];
                        }
                    }
                }
            }
        }
    }
    
    printf("Thread %d: Shortest path from (%d, %d) to (%d, %d) has distance: %d\n", 
           pathArgs->thread_id, pathArgs->startX, pathArgs->startY, pathArgs->endX, pathArgs->endY, pathArgs->distance[pathArgs->endX][pathArgs->endY]);
    
    return NULL;
}

void initializeGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2 ? 1 : INF;  // 1 represents a valid cell, INF is for blocking
        }
    }
}

int main() {
    srand(time(NULL));
    int grid[GRID_SIZE][GRID_SIZE];

    initializeGrid(grid);
    
    pthread_t threads[MAX_THREADS];
    PathfindingArgs args[MAX_THREADS];
    
    // Define start and end points for each thread
    for (int i = 0; i < MAX_THREADS; i++) {
        args[i].startX = rand() % GRID_SIZE;
        args[i].startY = rand() % GRID_SIZE;
        args[i].endX = rand() % GRID_SIZE;
        args[i].endY = rand() % GRID_SIZE;
        memcpy(args[i].grid, grid, sizeof(grid));
        args[i].thread_id = i;
        
        pthread_create(&threads[i], NULL, dijkstra, (void *)&args[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}