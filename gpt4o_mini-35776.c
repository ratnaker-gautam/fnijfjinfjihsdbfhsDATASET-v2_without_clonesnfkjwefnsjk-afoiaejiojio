//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define N 5

int maze[N][N] = {
    {1, 0, 0, 0, 0},
    {1, 1, 1, 0, 1},
    {0, 0, 1, 0, 1},
    {0, 1, 1, 1, 1},
    {0, 0, 0, 0, 1}
};

typedef struct {
    int x, y;
    int path[2 * N];
    int path_index;
} ThreadData;

void printPath(int path[], int path_index) {
    printf("Path: ");
    for (int i = 0; i < path_index; i += 2) {
        printf("(%d,%d) ", path[i], path[i + 1]);
    }
    printf("\n");
}

bool isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

void* solveMaze(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int x = data->x;
    int y = data->y;

    // Add current position to path
    data->path[data->path_index++] = x;
    data->path[data->path_index++] = y;

    // If we reached the destination
    if (x == N - 1 && y == N - 1) {
        printPath(data->path, data->path_index);
    } else {
        // Explore right
        if (isSafe(x, y + 1)) {
            ThreadData new_data = {x, y + 1, {0}, 0};
            pthread_t new_thread;
            pthread_create(&new_thread, NULL, solveMaze, &new_data);
            pthread_join(new_thread, NULL);
        }
        // Explore down
        if (isSafe(x + 1, y)) {
            ThreadData new_data = {x + 1, y, {0}, 0};
            pthread_t new_thread;
            pthread_create(&new_thread, NULL, solveMaze, &new_data);
            pthread_join(new_thread, NULL);
        }
        // Explore left
        if (isSafe(x, y - 1)) {
            ThreadData new_data = {x, y - 1, {0}, 0};
            pthread_t new_thread;
            pthread_create(&new_thread, NULL, solveMaze, &new_data);
            pthread_join(new_thread, NULL);
        }
        // Explore up
        if (isSafe(x - 1, y)) {
            ThreadData new_data = {x - 1, y, {0}, 0};
            pthread_t new_thread;
            pthread_create(&new_thread, NULL, solveMaze, &new_data);
            pthread_join(new_thread, NULL);
        }
    }

    // Backtrack
    data->path_index -= 2;  
    return NULL;
}

int main() {
    ThreadData data = {0, 0, {0}, 0};
    pthread_t initial_thread;

    // Start solving maze from (0,0) position
    pthread_create(&initial_thread, NULL, solveMaze, &data);
    pthread_join(initial_thread, NULL);

    return 0;
}