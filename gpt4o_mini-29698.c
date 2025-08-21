//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10
#define MAX_THREADS 4

typedef struct {
    int startRow;
    int endRow;
    int maze[SIZE][SIZE];
    bool visited[SIZE][SIZE];
    bool pathFound;
} ThreadData;

void initializeMaze(int maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            // Randomly create a maze 0: path, 1: wall
            maze[i][j] = (rand() % 5 == 0) ? 1 : 0; // arbitrary wall density
        }
    }
    maze[0][0] = 0; // Starting point
    maze[SIZE-1][SIZE-1] = 0; // End point
}

void printMaze(int maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int maze[SIZE][SIZE], bool visited[SIZE][SIZE], int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[x][y] == 0 && !visited[x][y]);
}

void* pathfind(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int startRow = data->startRow;
    int endRow = data->endRow;

    for (int i = startRow; i < endRow; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (data->maze[i][j] == 0 && !data->visited[i][j]) {
                data->visited[i][j] = true;

                // Check if we reached the end
                if (i == SIZE - 1 && j == SIZE - 1) {
                    data->pathFound = true;
                    return NULL;
                }

                // Explore neighbors
                // Down
                if (isSafe(data->maze, data->visited, i + 1, j)) {
                    if (data->pathFound) return NULL;
                    pathfind(&(ThreadData){i + 1, j}); // Recursive call
                }
                // Right
                if (isSafe(data->maze, data->visited, i, j + 1)) {
                    if (data->pathFound) return NULL;
                    pathfind(&(ThreadData){i, j + 1}); // Recursive call
                }
                // Up
                if (isSafe(data->maze, data->visited, i - 1, j)) {
                    if (data->pathFound) return NULL;
                    pathfind(&(ThreadData){i - 1, j}); // Recursive call
                }
                // Left
                if (isSafe(data->maze, data->visited, i, j - 1)) {
                    if (data->pathFound) return NULL;
                    pathfind(&(ThreadData){i, j - 1}); // Recursive call
                }

                data->visited[i][j] = false; // Backtrack
            }
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int maze[SIZE][SIZE];
    bool visited[SIZE][SIZE] = {false};
    bool pathFound = false;
    
    initializeMaze(maze);
    printf("Generated Maze:\n");
    printMaze(maze);

    pthread_t threads[MAX_THREADS];
    ThreadData threadData[MAX_THREADS];
    int rowsPerThread = SIZE / MAX_THREADS;

    for (int i = 0; i < MAX_THREADS; i++) {
        threadData[i].startRow = i * rowsPerThread;
        threadData[i].endRow = (i + 1) * rowsPerThread;
        for (int r = 0; r < SIZE; r++) {
            for (int c = 0; c < SIZE; c++) {
                threadData[i].maze[r][c] = maze[r][c];
                threadData[i].visited[r][c] = visited[r][c];
            }
        }
        threadData[i].pathFound = false;

        if (pthread_create(&threads[i], NULL, pathfind, (void*)&threadData[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
        if (threadData[i].pathFound) {
            pathFound = true;
        }
    }

    if (pathFound) {
        printf("Path found!\n");
    } else {
        printf("No path exists.\n");
    }

    return 0;
}