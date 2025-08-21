//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define VERTICES 5
#define COLORS 3

int graph[VERTICES][VERTICES] = {
    {0, 1, 1, 1, 0},
    {1, 0, 0, 1, 1},
    {1, 0, 0, 1, 1},
    {1, 1, 1, 0, 0},
    {0, 1, 1, 0, 0}
};

int color[VERTICES]; // Array to store colors assigned to vertices
pthread_mutex_t lock; // Mutex for thread synchronization

struct ThreadData {
    int vertex;
    int totalVertices;
};

// Function to check if the current color can be assigned to the vertex
int isSafe(int vertex, int c) {
    for (int i = 0; i < VERTICES; i++) {
        if (graph[vertex][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

// Function to assign colors to vertices
void* graphColoringUtil(void* arg) {
    struct ThreadData* data = (struct ThreadData*)arg;
    int vertex = data->vertex;

    if (vertex == data->totalVertices) {
        // All vertices are assigned a color
        pthread_mutex_lock(&lock);
        printf("Solution: ");
        for (int i = 0; i < VERTICES; i++) {
            printf("%d ", color[i]);
        }
        printf("\n");
        pthread_mutex_unlock(&lock);
        return NULL;
    }

    for (int c = 1; c <= COLORS; c++) {
        if (isSafe(vertex, c)) {
            color[vertex] = c;

            struct ThreadData newData = {vertex + 1, data->totalVertices};
            // Create a new thread for the next vertex
            pthread_t thread;
            pthread_create(&thread, NULL, graphColoringUtil, &newData);
            pthread_join(thread, NULL); // Wait for the thread to finish

            color[vertex] = 0; // Backtrack
        }
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);
    for (int i = 0; i < VERTICES; i++) {
        color[i] = 0; // Initialize colors
    }

    struct ThreadData data = {0, VERTICES};
    pthread_t initialThread;
    pthread_create(&initialThread, NULL, graphColoringUtil, &data);
    pthread_join(initialThread, NULL); // Wait for the initial thread to complete

    pthread_mutex_destroy(&lock);
    return 0;
}