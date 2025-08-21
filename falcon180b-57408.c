//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 1000
#define BUFFER_SIZE 1024

// Define the structure for each node in the network
typedef struct {
    int id;
    char ip[16];
    int port;
    int connections[MAX_CONNECTIONS];
    int num_connections;
} Node;

// Define the structure for each connection in the network
typedef struct {
    int node1;
    int node2;
} Connection;

// Declare global variables for the network topology
Node nodes[MAX_NODES];
Connection connections[MAX_CONNECTIONS];
int num_nodes;
int num_connections;

// Function to print the network topology
void print_topology() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s:%d\n", nodes[i].id, nodes[i].ip, nodes[i].port);
        for (int j = 0; j < nodes[i].num_connections; j++) {
            printf(" - Connected to Node %d\n", connections[nodes[i].connections[j]].node1);
        }
    }
}

// Function to initialize the network topology
void init_topology() {
    // Initialize the number of nodes and connections
    num_nodes = 0;
    num_connections = 0;

    // Add a new node to the network
    void add_node(char* ip, int port) {
        for (int i = 0; i < num_nodes; i++) {
            if (strcmp(nodes[i].ip, ip) == 0 && nodes[i].port == port) {
                printf("Node already exists!\n");
                return;
            }
        }
        if (num_nodes >= MAX_NODES) {
            printf("Maximum number of nodes reached!\n");
            return;
        }
        strcpy(nodes[num_nodes].ip, ip);
        nodes[num_nodes].port = port;
        nodes[num_nodes].id = num_nodes;
        num_nodes++;
    }

    // Connect two nodes in the network
    void connect_nodes(int node1, int node2) {
        for (int i = 0; i < num_connections; i++) {
            if (connections[i].node1 == node1 && connections[i].node2 == node2) {
                printf("Connection already exists!\n");
                return;
            }
        }
        if (num_connections >= MAX_CONNECTIONS) {
            printf("Maximum number of connections reached!\n");
            return;
        }
        connections[num_connections].node1 = node1;
        connections[num_connections].node2 = node2;
        nodes[node1].num_connections++;
        nodes[node2].num_connections++;
        num_connections++;
    }
}

// Function to run the network topology mapper
void* run_mapper(void* arg) {
    // Initialize the network topology
    init_topology();

    // Map the network topology
    while (1) {
        // Print the current network topology
        print_topology();

        // Sleep for 5 seconds
        sleep(5);
    }

    return NULL;
}

// Main function to start the network topology mapper
int main(int argc, char* argv[]) {
    // Initialize the pthread library
    pthread_t thread;

    // Create a new thread to run the network topology mapper
    pthread_create(&thread, NULL, run_mapper, NULL);

    // Join the main thread with the mapper thread
    pthread_join(thread, NULL);

    return 0;
}