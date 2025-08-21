//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define N 5 // Number of vertices
#define M 3 // Number of colors

int graph[N][N] = {
    {0, 1, 1, 1, 0},
    {1, 0, 1, 0, 1},
    {1, 1, 0, 1, 0},
    {1, 0, 1, 0, 1},
    {0, 1, 0, 1, 0}
};

int colors[N];
pthread_mutex_t lock;

bool isSafe(int node, int color) {
    for (int i = 0; i < N; i++) {
        if (graph[node][i] == 1 && colors[i] == color) {
            return false;
        }
    }
    return true;
}

void* colorGraph(void* arg) {
    int node = *((int*)arg);
    for (int c = 1; c <= M; c++) {
        pthread_mutex_lock(&lock);
        if (isSafe(node, c)) {
            colors[node] = c;
            printf("Node %d painted with color %d\n", node, c);
            pthread_mutex_unlock(&lock);
            return NULL; // Exit thread after coloring
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_t threads[N];
    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < N; i++) {
        colors[i] = 0; // Initialize all colors to 0 (uncolored)
        if (pthread_create(&threads[i], NULL, colorGraph, (void*)&i) != 0) {
            fprintf(stderr, "Error creating thread for node %d\n", i);
            return 1;
        }
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nResulting colors of the nodes:\n");
    for (int i = 0; i < N; i++) {
        printf("Node %d: Color %d\n", i, colors[i]);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}