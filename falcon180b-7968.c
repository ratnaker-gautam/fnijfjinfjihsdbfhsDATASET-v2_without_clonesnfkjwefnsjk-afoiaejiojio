//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000

typedef struct Node {
    int id;
    int x, y;
    int color;
    int degree;
    struct Edge *edges;
} Node;

typedef struct Edge {
    int to;
    int cost;
    struct Edge *next;
} Edge;

int rand_color() {
    return rand() % 7 + 1;
}

void init_node(Node *node, int id) {
    node->id = id;
    node->color = rand_color();
    node->degree = 0;
    node->edges = NULL;
}

void add_edge(Node *from, Node *to, int cost) {
    Edge *edge = (Edge *) malloc(sizeof(Edge));
    edge->to = to->id;
    edge->cost = cost;
    edge->next = from->edges;
    from->edges = edge;
    from->degree++;
    to->degree++;
}

void print_graph(Node *nodes, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d (%d): ", nodes[i].id, nodes[i].color);
        Edge *edge = nodes[i].edges;
        while (edge!= NULL) {
            printf("%d (%d) ", edge->to, edge->cost);
            edge = edge->next;
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Node nodes[MAX_NODES];
    int n = 0;

    for (int i = 0; i < MAX_NODES; i++) {
        init_node(&nodes[i], i);
        if (n < MAX_NODES - 1 && rand() % 2 == 0) {
            int j = rand() % n;
            add_edge(&nodes[i], &nodes[j], rand() % 101);
            add_edge(&nodes[j], &nodes[i], rand() % 101);
            n++;
        }
    }

    printf("Post-apocalyptic graph:\n");
    print_graph(nodes, n);

    return 0;
}