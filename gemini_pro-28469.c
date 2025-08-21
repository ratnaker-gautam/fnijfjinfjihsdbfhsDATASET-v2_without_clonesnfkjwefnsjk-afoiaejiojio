//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Define the maximum number of nodes in the network
#define MAX_NODES 100

// Define the maximum length of a node's name
#define MAX_NODE_NAME_LENGTH 32

// Define the maximum number of neighbors a node can have
#define MAX_NEIGHBORS 10

// Define the data structure representing a node in the network
typedef struct node {
  char name[MAX_NODE_NAME_LENGTH];
  int num_neighbors;
  char neighbors[MAX_NEIGHBORS][MAX_NODE_NAME_LENGTH];
} node;

// Define the data structure representing the network
typedef struct network {
  int num_nodes;
  node nodes[MAX_NODES];
} network;

// Function to print the network topology
void print_network(network *net) {
  for (int i = 0; i < net->num_nodes; i++) {
    printf("Node %s has %d neighbors:\n", net->nodes[i].name, net->nodes[i].num_neighbors);
    for (int j = 0; j < net->nodes[i].num_neighbors; j++) {
      printf("  %s\n", net->nodes[i].neighbors[j]);
    }
  }
}

// Main function
int main() {
  // Create a new network
  network net;

  // Initialize the network
  net.num_nodes = 0;

  // Add nodes to the network
  strcpy(net.nodes[0].name, "A");
  net.nodes[0].num_neighbors = 2;
  strcpy(net.nodes[0].neighbors[0], "B");
  strcpy(net.nodes[0].neighbors[1], "C");

  strcpy(net.nodes[1].name, "B");
  net.nodes[1].num_neighbors = 2;
  strcpy(net.nodes[1].neighbors[0], "A");
  strcpy(net.nodes[1].neighbors[1], "C");

  strcpy(net.nodes[2].name, "C");
  net.nodes[2].num_neighbors = 2;
  strcpy(net.nodes[2].neighbors[0], "A");
  strcpy(net.nodes[2].neighbors[1], "B");

  // Print the network topology
  print_network(&net);

  return 0;
}