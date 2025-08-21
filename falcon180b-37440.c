//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_LINKS 200

typedef struct {
    int id;
    char name[20];
    int links[MAX_LINKS];
    int link_count;
} Node;

void add_link(Node* node1, Node* node2) {
    node1->links[node1->link_count++] = node2->id;
    node2->links[node2->link_count++] = node1->id;
}

void print_node(Node* node) {
    printf("Node %d: %s\n", node->id, node->name);
    printf("Links:");
    for (int i = 0; i < node->link_count; i++) {
        printf(" %d", node->links[i]);
    }
    printf("\n");
}

void print_graph(Node* nodes, int node_count) {
    for (int i = 0; i < node_count; i++) {
        print_node(&nodes[i]);
    }
}

int main() {
    Node nodes[MAX_NODES];
    int node_count = 0;

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (strlen(input) == 0) {
            break;
        }

        if (node_count >= MAX_NODES) {
            printf("Error: Too many nodes!\n");
            exit(1);
        }

        char* name = strtok(input, ":");
        int id = atoi(name);
        strcpy(nodes[node_count].name, name);
        nodes[node_count].id = id;
        node_count++;
    }

    for (int i = 0; i < node_count; i++) {
        printf("Enter links for node %d (comma-separated):\n", nodes[i].id);
        fgets(input, sizeof(input), stdin);

        char* link_name = strtok(input, ",");
        while (link_name!= NULL) {
            int link_id = atoi(link_name);
            add_link(&nodes[i], &nodes[atoi(link_name)]);
            link_name = strtok(NULL, ",");
        }
    }

    print_graph(nodes, node_count);

    return 0;
}