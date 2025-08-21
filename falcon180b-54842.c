//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct node {
    int num;
    struct node *next;
} Node;

Node *nodes[MAX_NODES];

void init() {
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i] = NULL;
    }
}

Node *create_node(int num) {
    Node *node = (Node*) malloc(sizeof(Node));
    node->num = num;
    node->next = NULL;
    return node;
}

void add_edge(int from, int to) {
    Node *from_node = nodes[from];
    Node *to_node = nodes[to];
    if (from_node == NULL) {
        from_node = create_node(from);
        nodes[from] = from_node;
    }
    if (to_node == NULL) {
        to_node = create_node(to);
        nodes[to] = to_node;
    }
    from_node->next = to_node;
}

void print_graph() {
    for (int i = 0; i < MAX_NODES; i++) {
        Node *node = nodes[i];
        while (node!= NULL) {
            printf("%d -> %d\n", i, node->num);
            node = node->next;
        }
    }
}

int main() {
    init();
    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 0);
    add_edge(2, 3);
    add_edge(3, 4);
    add_edge(4, 3);
    print_graph();
    return 0;
}