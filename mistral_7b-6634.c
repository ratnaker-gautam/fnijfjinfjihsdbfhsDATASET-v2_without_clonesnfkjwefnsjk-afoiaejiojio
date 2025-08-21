//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    char name[50];
    int magic_power;
} Node;

typedef struct Edge {
    int source, destination;
    int spell_power;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes, num_edges;

void add_node(char *name, int magic_power) {
    if (num_nodes >= MAX_NODES) {
        printf("Graph is full.\n");
        return;
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].magic_power = magic_power;
    num_nodes++;
}

void add_edge(int source, int destination, int spell_power) {
    if (num_edges >= MAX_EDGES) {
        printf("Graph is full.\n");
        return;
    }
    edges[num_edges].source = source;
    edges[num_edges].destination = destination;
    edges[num_edges].spell_power = spell_power;
    num_edges++;
}

void print_graph() {
    printf("=== MAGICAL WORLD GRAPH ===\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("\n%s (Magic Power: %d)", nodes[i].name, nodes[i].magic_power);
        for (int j = 0; j < num_edges; j++) {
            if (edges[j].source == i) {
                printf("\n-> %s (Spell Power: %d)", nodes[edges[j].destination].name, edges[j].spell_power);
            }
        }
    }
}

int main() {
    add_node("Dragon", 100);
    add_node("Phoenix", 90);
    add_node("Unicorn", 80);
    add_node("Goblin", 50);
    add_node("Mermaid", 70);

    add_edge(0, 1, 20);
    add_edge(0, 2, 15);
    add_edge(1, 2, 10);
    add_edge(1, 3, 25);
    add_edge(2, 4, 30);

    print_graph();

    return 0;
}