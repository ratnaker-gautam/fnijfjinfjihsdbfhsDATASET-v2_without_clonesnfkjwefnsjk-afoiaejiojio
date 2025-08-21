//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int adjacency[MAX_NODES];
    int connected_nodes_count;
} Node;

Node network[MAX_NODES];
int node_count = 0;

void add_node(const char *name) {
    if (node_count < MAX_NODES) {
        strcpy(network[node_count].name, name);
        network[node_count].connected_nodes_count = 0;
        for (int i = 0; i < MAX_NODES; i++)
            network[node_count].adjacency[i] = 0;
        node_count++;
    } else {
        printf("Network node limit reached.\n");
    }
}

void connect_nodes(int node1_index, int node2_index) {
    if (node1_index < node_count && node2_index < node_count) {
        network[node1_index].adjacency[node2_index] = 1;
        network[node2_index].adjacency[node1_index] = 1;
        network[node1_index].connected_nodes_count++;
        network[node2_index].connected_nodes_count++;
    }
}

void print_network() {
    printf("Network Topology:\n");
    for (int i = 0; i < node_count; i++) {
        printf("Node %s is connected to: ", network[i].name);
        for (int j = 0; j < node_count; j++) {
            if (network[i].adjacency[j] == 1) {
                printf("%s ", network[j].name);
            }
        }
        printf("\n");
    }
}

void find_shortest_path(int start_index, int end_index) {
    int visited[MAX_NODES] = {0};
    int parent[MAX_NODES];
    int queue[MAX_NODES];
    int front = 0, back = 0;

    memset(parent, -1, sizeof(parent));
    visited[start_index] = 1;
    queue[back++] = start_index;

    while (front != back) {
        int current = queue[front++];
        for (int i = 0; i < node_count; i++) {
            if (network[current].adjacency[i] == 1 && !visited[i]) {
                visited[i] = 1;
                parent[i] = current;
                queue[back++] = i;
                if (i == end_index) {
                    goto found_path;
                }
            }
        }
    }

found_path:
    if (parent[end_index] == -1) {
        printf("No path from %s to %s\n", network[start_index].name, network[end_index].name);
        return;
    }

    printf("Shortest path from %s to %s: ", network[start_index].name, network[end_index].name);
    int path[MAX_NODES];
    int idx = 0;
    for (int i = end_index; i != -1; i = parent[i]) {
        path[idx++] = i;
    }

    for (int i = idx - 1; i >= 0; i--) {
        printf("%s ", network[path[i]].name);
    }
    printf("\n");
}

int main() {
    add_node("Router");
    add_node("Switch");
    add_node("Server1");
    add_node("Server2");
    add_node("PC1");
    add_node("PC2");

    connect_nodes(0, 1); // Router <-> Switch
    connect_nodes(1, 2); // Switch <-> Server1
    connect_nodes(1, 3); // Switch <-> Server2
    connect_nodes(1, 4); // Switch <-> PC1
    connect_nodes(1, 5); // Switch <-> PC2

    print_network();

    find_shortest_path(0, 2); // Router to Server1

    return 0;
}