//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_COLORS 10

typedef struct node {
    int color;
    int degree;
} node_t;

typedef struct graph {
    int num_nodes;
    node_t nodes[MAX_NODES];
} graph_t;

void print_graph(graph_t* g) {
    printf("Graph nodes:\n");
    for (int i = 0; i < g->num_nodes; i++) {
        node_t* node = &g->nodes[i];
        printf("Node %d: %d\n", i, node->color);
    }
}

int get_node_degree(graph_t* g, int node_id) {
    node_t* node = &g->nodes[node_id];
    int degree = 0;
    for (int i = 0; i < g->num_nodes; i++) {
        if (node->color == g->nodes[i].color) {
            degree++;
        }
    }
    return degree;
}

void bfs(graph_t* g, int start_node) {
    int visited[MAX_NODES] = {0};
    int queue[MAX_NODES];
    int front = 0, rear = 0;

    queue[rear++] = start_node;
    visited[start_node] = 1;

    while (front < rear) {
        int curr_node = queue[front++];

        for (int i = 0; i < g->num_nodes; i++) {
            if (g->nodes[i].color!= g->nodes[curr_node].color) {
                if (!visited[i]) {
                    visited[i] = 1;
                    queue[rear++] = i;
                }
            }
        }
    }
}

void dfs(graph_t* g, int start_node) {
    int visited[MAX_NODES] = {0};
    int stack[MAX_NODES];
    int top = -1;

    visited[start_node] = 1;
    stack[++top] = start_node;

    while (top >= 0) {
        int curr_node = stack[top--];

        for (int i = 0; i < g->num_nodes; i++) {
            if (g->nodes[i].color!= g->nodes[curr_node].color) {
                if (!visited[i]) {
                    visited[i] = 1;
                    stack[++top] = i;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    graph_t g;
    g.num_nodes = MAX_NODES;
    g.nodes[0].color = 0;
    g.nodes[0].degree = 0;
    g.nodes[1].color = 1;
    g.nodes[1].degree = 0;
    g.nodes[2].color = 2;
    g.nodes[2].degree = 0;

    for (int i = 3; i < MAX_NODES; i++) {
        g.nodes[i].color = rand() % MAX_COLORS;
        g.nodes[i].degree = rand() % MAX_NODES;
    }

    printf("Graph nodes:\n");
    print_graph(&g);

    int start_node = rand() % MAX_NODES;
    bfs(&g, start_node);
    printf("BFS traversal:\n");
    print_graph(&g);

    start_node = rand() % MAX_NODES;
    dfs(&g, start_node);
    printf("DFS traversal:\n");
    print_graph(&g);

    return 0;
}