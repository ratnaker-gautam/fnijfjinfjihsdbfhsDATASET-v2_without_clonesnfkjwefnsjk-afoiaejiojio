//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

#define MAX_NODES 100
#define MAX_LINES 500

struct node {
    char name[50];
    int x, y;
    int connected[MAX_NODES];
    int num_connections;
};

struct line {
    int from;
    int to;
};

struct node nodes[MAX_NODES];
struct line lines[MAX_LINES];
int num_nodes = 0;
int num_lines = 0;

void add_node(char *name, int x, int y) {
    nodes[num_nodes].name[0] = '\0';
    strncat(nodes[num_nodes].name, name, 50);
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    num_nodes++;
}

int find_node(char *name) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_line(int from, int to) {
    lines[num_lines].from = from;
    lines[num_lines].to = to;
    num_lines++;
}

int main() {
    add_node("A", 0, 0);
    add_node("B", 500, 0);
    add_node("C", 1000, 0);
    add_node("D", 1500, 0);
    add_line(0, 1);
    add_line(1, 2);
    add_line(2, 3);

    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%s (%d,%d)\n", nodes[i].name, nodes[i].x, nodes[i].y);
    }

    for (i = 0; i < num_lines; i++) {
        printf("Line %d: %s -> %s\n", i+1, nodes[lines[i].from].name, nodes[lines[i].to].name);
    }

    return 0;
}