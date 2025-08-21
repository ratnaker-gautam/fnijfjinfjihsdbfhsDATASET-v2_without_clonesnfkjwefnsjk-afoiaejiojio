//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of nodes in the network
#define MAX_NODES 100

// Define the maximum size of a message
#define MAX_MESSAGE_SIZE 100

// Define the maximum number of hops a message can travel
#define MAX_HOPS 10

// Define the network topology
struct node {
    int id;
    double x;
    double y;
    int num_neighbors;
    int neighbors[MAX_NODES];
};

// Define the message structure
struct message {
    int source;
    int destination;
    char data[MAX_MESSAGE_SIZE];
    int hops;
};

// Initialize the network
struct node nodes[MAX_NODES];
int num_nodes = 0;

// Initialize the message queue
struct message message_queue[MAX_NODES];
int num_messages = 0;

// Initialize the routing table
int routing_table[MAX_NODES][MAX_NODES];

// Add a node to the network
void add_node(int id, double x, double y) {
    nodes[num_nodes].id = id;
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    nodes[num_nodes].num_neighbors = 0;
    num_nodes++;
}

// Add a link between two nodes
void add_link(int node1, int node2) {
    nodes[node1].neighbors[nodes[node1].num_neighbors] = node2;
    nodes[node1].num_neighbors++;
    nodes[node2].neighbors[nodes[node2].num_neighbors] = node1;
    nodes[node2].num_neighbors++;
}

// Send a message from one node to another
void send_message(int source, int destination, char *data) {
    struct message message;
    message.source = source;
    message.destination = destination;
    strcpy(message.data, data);
    message.hops = 0;
    message_queue[num_messages] = message;
    num_messages++;
}

// Update the routing table
void update_routing_table() {
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            if (i == j) {
                routing_table[i][j] = 0;
            } else {
                routing_table[i][j] = -1;
            }
        }
    }
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < nodes[i].num_neighbors; j++) {
            int neighbor = nodes[i].neighbors[j];
            if (routing_table[i][neighbor] == -1) {
                routing_table[i][neighbor] = 1;
            }
        }
    }
    for (int k = 0; k < num_nodes; k++) {
        for (int i = 0; i < num_nodes; i++) {
            for (int j = 0; j < num_nodes; j++) {
                if (routing_table[i][k] != -1 && routing_table[k][j] != -1) {
                    if (routing_table[i][j] == -1 || routing_table[i][j] > routing_table[i][k] + routing_table[k][j]) {
                        routing_table[i][j] = routing_table[i][k] + routing_table[k][j];
                    }
                }
            }
        }
    }
}

// Deliver messages to their destinations
void deliver_messages() {
    for (int i = 0; i < num_messages; i++) {
        struct message message = message_queue[i];
        if (message.hops >= MAX_HOPS) {
            printf("Message from node %d to node %d timed out.\n", message.source, message.destination);
            continue;
        }
        int next_hop = routing_table[message.source][message.destination];
        if (next_hop == -1) {
            printf("No path from node %d to node %d.\n", message.source, message.destination);
            continue;
        }
        message.hops++;
        message_queue[i] = message;
        send_message(message.source, next_hop, message.data);
    }
}

// Print the network topology
void print_network() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: (%f, %f)\n", nodes[i].id, nodes[i].x, nodes[i].y);
        for (int j = 0; j < nodes[i].num_neighbors; j++) {
            printf("  - Node %d\n", nodes[i].neighbors[j]);
        }
    }
}

// Print the routing table
void print_routing_table() {
    printf("Routing table:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("  Node %d:", i);
        for (int j = 0; j < num_nodes; j++) {
            if (routing_table[i][j] == -1) {
                printf(" -");
            } else {
                printf(" %d", routing_table[i][j]);
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Add nodes to the network
    add_node(0, 0.0, 0.0);
    add_node(1, 1.0, 0.0);
    add_node(2, 2.0, 0.0);
    add_node(3, 0.0, 1.0);
    add_node(4, 1.0, 1.0);
    add_node(5, 2.0, 1.0);

    // Add links between the nodes
    add_link(0, 1);
    add_link(0, 3);
    add_link(1, 2);
    add_link(1, 4);
    add_link(2, 5);
    add_link(3, 4);
    add_link(4, 5);

    // Print the network topology
    print_network();

    // Update the routing table
    update_routing_table();

    // Print the routing table
    print_routing_table();

    // Send messages between the nodes
    send_message(0, 5, "Hello from node 0 to node 5");
    send_message(2, 1, "Hello from node 2 to node 1");
    send_message(4, 3, "Hello from node 4 to node 3");

    // Deliver the messages
    deliver_messages();

    return 0;
}