//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_NODES 100
#define MAX_THREADS 10

typedef struct {
    int id;
    char name[20];
    int neighbors[MAX_NODES];
    int num_neighbors;
} Node;

typedef struct {
    int start;
    int end;
} Range;

Node nodes[MAX_NODES];
int num_nodes = 0;

void addNode(char* name) {
    if (num_nodes == MAX_NODES) {
        printf("Error: Too many nodes\n");
        return;
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].num_neighbors = 0;
    num_nodes++;
}

void addNeighbor(int node1, int node2) {
    if (node1 >= num_nodes || node2 >= num_nodes) {
        printf("Error: Invalid node IDs\n");
        return;
    }
    nodes[node1].neighbors[nodes[node1].num_neighbors++] = node2;
}

void* threadFunc(void* arg) {
    Range* range = arg;
    int start = range->start;
    int end = range->end;

    for (int i = start; i < end; i++) {
        for (int j = 0; j < nodes[i].num_neighbors; j++) {
            int neighbor = nodes[i].neighbors[j];
            if (neighbor >= start && neighbor < end) {
                printf("%d -> %d\n", i, neighbor);
            }
        }
    }

    return NULL;
}

int main() {
    addNode("Node 1");
    addNode("Node 2");
    addNode("Node 3");
    addNeighbor(0, 1);
    addNeighbor(0, 2);
    addNeighbor(1, 2);
    
    int num_threads = 3;
    pthread_t threads[num_threads];
    Range ranges[num_threads];

    int nodes_per_thread = num_nodes / num_threads;
    for (int i = 0; i < num_threads; i++) {
        int start = i * nodes_per_thread;
        int end = (i == num_threads - 1)? num_nodes : start + nodes_per_thread - 1;
        ranges[i].start = start;
        ranges[i].end = end;
        pthread_create(&threads[i], NULL, threadFunc, &ranges[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}