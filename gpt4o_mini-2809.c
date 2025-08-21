//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define N 5 // Size of the maze
#define THREAD_COUNT 4 // Number of threads to utilize

int maze[N][N] = {
    { 1, 0, 0, 0, 0 },
    { 1, 1, 1, 0, 1 },
    { 0, 0, 1, 0, 1 },
    { 0, 1, 1, 1, 0 },
    { 0, 0, 0, 1, 1 }
};

int path[N][N] = { 0 }; 
int found = 0;

typedef struct {
    int thread_id;
    int start_row;
    int end_row;
} ThreadData;

bool isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

void *findPath(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int start_row = data->start_row;
    int end_row = data->end_row;
    int x = 0, y = 0;

    // Search for path
    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < N; j++) {
            if (isValid(i, j) && 
                (i == N-1 && j == N-1)) { // Found exit
                path[i][j] = 1;
                found = 1;
                return NULL;
            }
            if (found == 1) return NULL;
        }
    }
    return NULL;
}

void printPath() {
    if (found) {
        printf("Path to exit:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (path[i][j] == 1)
                    printf("1 ");
                else
                    printf("0 ");
            }
            printf("\n");
        }
    } else {
        printf("No path found.\n");
    }
}

int main() {
    pthread_t threads[THREAD_COUNT];
    ThreadData thread_data[THREAD_COUNT];

    int rows_per_thread = N / THREAD_COUNT;

    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_row = i * rows_per_thread;
        thread_data[i].end_row = (i == THREAD_COUNT - 1) ? N : (i + 1) * rows_per_thread;

        pthread_create(&threads[i], NULL, findPath, (void *)&thread_data[i]);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printPath();

    return 0;
}