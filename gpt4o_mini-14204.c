//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_NODES 10
#define MAX_CONNECTIONS 5

typedef struct {
    int node_id;
    int connections[MAX_CONNECTIONS];
    int connection_count;
} Node;

Node network[MAX_NODES];
int total_nodes = 0;
pthread_mutex_t lock;

void* mapNode(void* arg) {
    Node* node = (Node*)arg;
    pthread_mutex_lock(&lock);
    printf("Mapping Node %d: ", node->node_id);
    
    for (int i = 0; i < node->connection_count; i++) {
        printf("Connected to Node %d ", node->connections[i]);
    }
    
    printf("\n");
    pthread_mutex_unlock(&lock);
    return NULL;
}

void addNode(int node_id) {
    if (total_nodes >= MAX_NODES) return;
    network[total_nodes].node_id = node_id;
    network[total_nodes].connection_count = 0;
    total_nodes++;
}

void addConnection(int node_id, int connected_node_id) {
    for (int i = 0; i < total_nodes; i++) {
        if (network[i].node_id == node_id) {
            network[i].connections[network[i].connection_count] = connected_node_id;
            network[i].connection_count++;
            break;
        }
    }
}

void initializeNetwork() {
    pthread_mutex_init(&lock, NULL);
}

void cleanupNetwork() {
    pthread_mutex_destroy(&lock);
}

int main() {
    initializeNetwork();

    addNode(1);
    addNode(2);
    addNode(3);
    addNode(4);
    
    addConnection(1, 2);
    addConnection(1, 3);
    addConnection(2, 4);
    addConnection(3, 4);
    
    pthread_t threads[MAX_NODES];
    
    for (int i = 0; i < total_nodes; i++) {
        pthread_create(&threads[i], NULL, mapNode, (void*)&network[i]);
    }
    
    for (int i = 0; i < total_nodes; i++) {
        pthread_join(threads[i], NULL);
    }

    cleanupNetwork();
    return 0;
}