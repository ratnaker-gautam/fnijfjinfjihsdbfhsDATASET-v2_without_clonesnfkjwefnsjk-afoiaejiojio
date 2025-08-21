//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define NODE_NUM 10
#define EDGE_NUM 15

typedef struct {
    char name[32];
    int id;
    int degree;
    bool visited;
} Node;

typedef struct {
    int start;
    int end;
    int weight;
} Edge;

Node nodes[NODE_NUM];
Edge edges[EDGE_NUM];

void init_nodes() {
    for (int i = 0; i < NODE_NUM; i++) {
        strcpy(nodes[i].name, "Node ");
        char num[32];
        sprintf(num, "%d", i + 1);
        strcat(nodes[i].name, num);
        nodes[i].id = i;
        nodes[i].degree = 0;
        nodes[i].visited = false;
    }
}

void init_edges() {
    int count = 0;
    for (int i = 0; i < NODE_NUM; i++) {
        for (int j = i + 1; j < NODE_NUM; j++) {
            Edge edge = {i, j, rand() % 100};
            edges[count++] = edge;
        }
    }
}

void print_node(Node node) {
    printf("%s (%d)\n", node.name, node.id);
}

void print_edge(Edge edge) {
    printf("%d -> %d (%d)\n", edge.start, edge.end, edge.weight);
}

void print_graph() {
    for (int i = 0; i < NODE_NUM; i++) {
        print_node(nodes[i]);
    }
    for (int i = 0; i < EDGE_NUM; i++) {
        print_edge(edges[i]);
    }
}

void dfs(int start) {
    nodes[start].visited = true;
    printf("%s is visited\n", nodes[start].name);
    for (int i = 0; i < NODE_NUM; i++) {
        if (i!= start && edges[i].end == start &&!nodes[i].visited) {
            printf("%s is connected to %s\n", nodes[start].name, nodes[i].name);
            dfs(i);
        }
    }
}

int main() {
    init_nodes();
    init_edges();
    print_graph();
    dfs(0);
    return 0;
}