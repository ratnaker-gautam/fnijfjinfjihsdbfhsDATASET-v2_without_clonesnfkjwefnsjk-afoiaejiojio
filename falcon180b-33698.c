//Falcon-180B DATASET v1.0 Category: Recursive ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define MAX_WEIGHT 1000

typedef struct node {
    int id;
    int visited;
} node_t;

typedef struct edge {
    int start;
    int end;
    int weight;
} edge_t;

node_t nodes[MAX_NODES];
edge_t edges[MAX_EDGES];

void init_graph() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].visited = 0;
    }
}

void generate_graph() {
    int i, j, k;
    srand(time(NULL));
    for (i = 0; i < MAX_EDGES; i++) {
        j = rand() % MAX_NODES;
        k = rand() % MAX_NODES;
        edges[i].start = j;
        edges[i].end = k;
        edges[i].weight = rand() % MAX_WEIGHT;
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < MAX_NODES; i++) {
        printf("%d ", nodes[i].id);
    }
    printf("\n");
    for (i = 0; i < MAX_EDGES; i++) {
        printf("%d -> %d (%d)\n", edges[i].start, edges[i].end, edges[i].weight);
    }
}

void dfs_recursive(int node_id) {
    int i, j;
    printf("%d ", nodes[node_id].id);
    nodes[node_id].visited = 1;
    for (i = 0; i < MAX_EDGES; i++) {
        j = edges[i].start;
        if (j == node_id &&!nodes[edges[i].end].visited) {
            dfs_recursive(edges[i].end);
        } else if (j == node_id && nodes[edges[i].end].visited) {
            continue;
        } else if (!nodes[j].visited && edges[i].end == node_id) {
            dfs_recursive(j);
        }
    }
}

int main() {
    init_graph();
    generate_graph();
    print_graph();
    dfs_recursive(0);
    return 0;
}