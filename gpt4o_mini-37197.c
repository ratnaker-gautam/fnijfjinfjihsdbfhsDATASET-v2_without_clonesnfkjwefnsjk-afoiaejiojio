//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <ifaddrs.h>

#define MAX_NODES 100
#define BUFFER_SIZE 256

typedef struct {
    char ip_address[INET_ADDRSTRLEN];
    int reachable;
} Node;

Node network_nodes[MAX_NODES];
int node_count = 0;

void discover_nodes(const char *network_prefix) {
    char command[BUFFER_SIZE];
    for (int i = 1; i < 255; i++) {
        snprintf(command, sizeof(command), "ping -c 1 %s.%d > /dev/null 2>&1", network_prefix, i);
        if (system(command) == 0) {
            snprintf(network_nodes[node_count].ip_address, sizeof(network_nodes[node_count].ip_address), "%s.%d", network_prefix, i);
            network_nodes[node_count].reachable = 1;
            node_count++;
        }
    }
}

void print_nodes() {
    printf("Discovered Nodes:\n");
    for (int i = 0; i < node_count; i++) {
        if (network_nodes[i].reachable) {
            printf("Node IP: %s\n", network_nodes[i].ip_address);
        }
    }
}

void print_usage() {
    printf("Usage: network_mapper <network_prefix>\n");
    printf("Example: network_mapper 192.168.1\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    const char *network_prefix = argv[1];

    // Discover nodes on the network
    discover_nodes(network_prefix);
    
    // Print the discovered nodes
    print_nodes();

    return EXIT_SUCCESS;
}