//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 500

typedef struct node {
    int id;
    char name[20];
    int is_visited;
    struct node *next;
} Node;

typedef struct edge {
    int src_id;
    int dest_id;
    struct edge *next;
} Edge;

Node *create_node(int id, char *name) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory error\n");
        exit(0);
    }
    new_node->id = id;
    strcpy(new_node->name, name);
    new_node->is_visited = 0;
    new_node->next = NULL;
    return new_node;
}

Edge *create_edge(int src_id, int dest_id) {
    Edge *new_edge = (Edge *)malloc(sizeof(Edge));
    if (new_edge == NULL) {
        printf("Memory error\n");
        exit(0);
    }
    new_edge->src_id = src_id;
    new_edge->dest_id = dest_id;
    new_edge->next = NULL;
    return new_edge;
}

void add_edge(Node *graph, int src_id, int dest_id) {
    Edge *new_edge = create_edge(src_id, dest_id);
    if (graph->next == NULL) {
        graph->next = new_edge;
    } else {
        Node *temp = graph->next;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_edge;
    }
}

void dfs(Node *node) {
    node->is_visited = 1;
    printf("%d %s\n", node->id, node->name);
    Node *temp = node->next;
    while (temp!= NULL) {
        if (temp->is_visited == 0) {
            dfs(temp);
        }
        temp = temp->next;
    }
}

int main() {
    Node *graph = create_node(1, "A");
    add_edge(graph, 1, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 2, 4);
    add_edge(graph, 3, 4);
    add_edge(graph, 4, 5);

    printf("DFS traversal starting from node 1:\n");
    dfs(graph);

    return 0;
}