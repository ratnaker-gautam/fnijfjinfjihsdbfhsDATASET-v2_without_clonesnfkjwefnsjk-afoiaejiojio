//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODE_NUM 500
#define MAX_EDGE_NUM 1000

typedef struct {
    int val;
    int next;
} AdjList;

typedef struct {
    int num;
    char name[20];
} Node;

Node nodes[MAX_NODE_NUM];
AdjList adj_list[MAX_NODE_NUM];

int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    nodes[num_nodes].num = num_nodes;
    strcpy(nodes[num_nodes].name, name);
    adj_list[num_nodes].val = 0;
    adj_list[num_nodes].next = -1;
    num_nodes++;
}

void add_edge(int node1, int node2) {
    adj_list[node1].val++;
    adj_list[node1].next = find_node(node2);
    adj_list[node2].val++;
    adj_list[node2].next = find_node(node1);
    num_edges++;
}

int find_node(int node_num) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (nodes[i].num == node_num) {
            return i;
        }
    }
    return -1;
}

void print_graph() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%d %s\n", i, nodes[i].name);
        int j = adj_list[i].next;
        while (j!= -1) {
            printf("%d ", j);
            j = adj_list[j].next;
        }
        printf("\n");
    }
}

int main() {
    add_node("Alice");
    add_node("Bob");
    add_node("Charlie");
    add_node("David");
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 3);
    print_graph();
    return 0;
}