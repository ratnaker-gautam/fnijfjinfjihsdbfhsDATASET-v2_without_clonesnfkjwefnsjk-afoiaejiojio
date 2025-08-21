//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTS 100

typedef struct Node {
    int ver;
    struct Node* next;
} Node;

void dfs(Node* node, int* visited, int* colors, int current_color) {
    visited[node->ver] = 1;
    colors[node->ver] = current_color;

    for (Node* child = node->next; child; child) {
        if (!visited[child->ver]) {
            dfs(child, visited, colors, current_color);
        }
    }
}

int main() {
    int num_verts = 5;
    Node* graph[MAX_VERTS];
    for (int i = 0; i < num_verts; i++) {
        graph[i] = NULL;
    }

    graph[0] = malloc(sizeof(Node));
    graph[0]->ver = 0;
    graph[0]->next = graph[1];

    graph[1] = malloc(sizeof(Node));
    graph[1]->ver = 1;
    graph[1]->next = graph[2];

    graph[2] = malloc(sizeof(Node));
    graph[2]->ver = 2;
    graph[2]->next = graph[3];

    graph[3] = malloc(sizeof(Node));
    graph[3]->ver = 3;
    graph[3]->next = graph[4];

    graph[4] = malloc(sizeof(Node));
    graph[4]->ver = 4;

    int visited[MAX_VERTS] = {0};
    int colors[MAX_VERTS] = {0};

    dfs(graph[0], visited, colors, 1);

    for (int i = 0; i < num_verts; i++) {
        printf("Vertex %d has color %d\n", i, colors[i]);
    }

    return 0;
}