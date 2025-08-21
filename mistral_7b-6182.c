//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define NODE_SIZE sizeof(struct Node)

struct Node {
    int id;
    char name[20];
    int neighbours_count;
    struct Node *neighbours[MAX_NODES];
};

void print_node(struct Node *node) {
    printf("%s (%d)\n", node->name, node->id);
    printf("Neighbours: ");
    for (int i = 0; i < node->neighbours_count; i++) {
        printf("%s ", node->neighbours[i]->name);
    }
    printf("\n");
}

void add_neighbour(struct Node *node, struct Node *neighbour) {
    neighbour->neighbours_count++;
    node->neighbours[node->neighbours_count - 1] = neighbour;
}

int main() {
    struct Node nodes[MAX_NODES];

    // Initialize nodes
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        strcpy(nodes[i].name, "Villager");
        nodes[i].neighbours_count = 0;
    }

    // Create nodes and connect them in a medieval style
    struct Node *alexander = &nodes[0];
    struct Node *maria = &nodes[1];
    struct Node *walter = &nodes[2];
    struct Node *isabella = &nodes[3];
    struct Node *oliver = &nodes[4];

    strcpy(alexander->name, "Alexander the Brave");
    strcpy(maria->name, "Maria the Wise");
    strcpy(walter->name, "Walter the Skillful");
    strcpy(isabella->name, "Isabella the Beautiful");
    strcpy(oliver->name, "Oliver the Strong");

    add_neighbour(alexander, walter);
    add_neighbour(walter, alexander);
    add_neighbour(alexander, isabella);
    add_neighbour(isabella, alexander);
    add_neighbour(isabella, oliver);
    add_neighbour(oliver, isabella);

    printf("Medieval Data Structure Visualization:\n");
    print_node(alexander);
    print_node(maria);
    print_node(walter);
    print_node(isabella);
    print_node(oliver);

    return 0;
}