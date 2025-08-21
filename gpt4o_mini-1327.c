//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 256

typedef struct {
    int id;
    char name[BUFFER_SIZE];
    char ip[BUFFER_SIZE];
    int connections[MAX_CONNECTIONS];
    int connection_count;
    pthread_mutex_t lock;
} Node;

Node nodes[MAX_NODES];
int node_count = 0;

void log_event(const char *message) {
    time_t now;
    time(&now);
    char *timestamp = ctime(&now);
    timestamp[strlen(timestamp) - 1] = '\0'; // Remove newline
    printf("[%s] %s\n", timestamp, message);
}

void *simulate_network_activity(void *arg) {
    Node *node = (Node *)arg;
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&node->lock);
        log_event(node->name);
        pthread_mutex_unlock(&node->lock);
        usleep(100000); // Sleep for 100 milliseconds
    }
    return NULL;
}

void initialize_node(Node *node, int id, const char *name, const char *ip) {
    node->id = id;
    strcpy(node->name, name);
    strcpy(node->ip, ip);
    node->connection_count = 0;
    pthread_mutex_init(&node->lock, NULL);
}

void add_connection(Node *node, int connection_id) {
    if (node->connection_count < MAX_CONNECTIONS) {
        node->connections[node->connection_count++] = connection_id;
        log_event("Connection established");
    } else {
        log_event("Maximum connections reached");
    }
}

int main() {
    pthread_t threads[MAX_NODES];

    // Initialize nodes
    initialize_node(&nodes[node_count++], 1, "NeonSaint", "192.168.0.101");
    initialize_node(&nodes[node_count++], 2, "CyberShadow", "192.168.0.102");
    initialize_node(&nodes[node_count++], 3, "SynthWave", "192.168.0.103");

    // Set up some connections
    add_connection(&nodes[0], nodes[1].id);
    add_connection(&nodes[0], nodes[2].id);
    add_connection(&nodes[1], nodes[0].id);
    add_connection(&nodes[1], nodes[2].id);
    add_connection(&nodes[2], nodes[0].id);

    // Create simulation threads
    for (int i = 0; i < node_count; i++) {
        pthread_create(&threads[i], NULL, simulate_network_activity, (void *)&nodes[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < node_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up resources
    for (int i = 0; i < node_count; i++) {
        pthread_mutex_destroy(&nodes[i].lock);
    }

    return 0;
}