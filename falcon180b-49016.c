//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
    int degree;
    int *adjacent;
} Node;

void addEdge(Node *node1, int id2) {
    node1->adjacent[node1->degree++] = id2;
}

void printGraph(Node *nodes, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d %s (%d edges): ", nodes[i].id, nodes[i].name, nodes[i].degree);
        for (int j = 0; j < nodes[i].degree; j++) {
            printf("%d ", nodes[i].adjacent[j]);
        }
        printf("\n");
    }
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    Node nodes[MAX_NODES];
    memset(nodes, 0, sizeof(nodes));

    for (int i = 0; i < n; i++) {
        scanf("%d %s", &nodes[i].id, nodes[i].name);
        nodes[i].degree = 0;
        nodes[i].adjacent = (int *)malloc(MAX_EDGES * sizeof(int));
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(&nodes[u-1], v-1);
    }

    printGraph(nodes, n);

    return 0;
}