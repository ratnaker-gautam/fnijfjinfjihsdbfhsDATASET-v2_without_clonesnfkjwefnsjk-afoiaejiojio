//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define NODES 1000
#define EDGES 2000
#define NUM_THREADS 4
#define MAX_EDGES 500

typedef struct {
    int u;
    int v;
    float resistance;
} Edge;

Edge edges[EDGES];
float voltages[NODES];

void *thread_func(void *arg) {
    int start = *(int *) arg;
    int end = start + MAX_EDGES;

    for (int i = start; i < end; i++) {
        Edge edge = edges[i];
        float delta_v = voltages[edge.v] - voltages[edge.u];
        float current = delta_v / edge.resistance;

        voltages[edge.u] += current * edge.resistance;
        voltages[edge.v] -= current * edge.resistance;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < EDGES; i++) {
        int u = rand() % NODES;
        int v = rand() % NODES;
        while (u == v) {
            v = rand() % NODES;
        }
        edges[i].u = u;
        edges[i].v = v;
        edges[i].resistance = rand() % 1000;
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        int start = i * MAX_EDGES / NUM_THREADS;
        int end = (i + 1) * MAX_EDGES / NUM_THREADS;
        pthread_create(&threads[i], NULL, thread_func, &start);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NODES; i++) {
        printf("Node %d: %.2fV\n", i, voltages[i]);
    }

    return 0;
}