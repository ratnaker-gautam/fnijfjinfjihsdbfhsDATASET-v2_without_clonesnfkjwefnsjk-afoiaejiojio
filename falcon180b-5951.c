//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_LINKS 200
#define MAX_LINK_NAME 50
#define MAX_NODE_NAME 50

struct node {
    char name[MAX_NODE_NAME];
    int id;
    int x, y;
};

struct link {
    char name[MAX_LINK_NAME];
    int id;
    int from, to;
};

struct node nodes[MAX_NODES];
int num_nodes = 0;

struct link links[MAX_LINKS];
int num_links = 0;

void add_node(char* name, int x, int y) {
    nodes[num_nodes].name[0] = '\0';
    strncat(nodes[num_nodes].name, name, MAX_NODE_NAME-1);
    nodes[num_nodes].id = num_nodes + 1;
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    num_nodes++;
}

void add_link(char* name, int from, int to) {
    links[num_links].name[0] = '\0';
    strncat(links[num_links].name, name, MAX_LINK_NAME-1);
    links[num_links].id = num_links + 1;
    links[num_links].from = from;
    links[num_links].to = to;
    num_links++;
}

void draw_node(int id) {
    printf("O");
}

void draw_link(int id) {
    printf("-");
}

int main() {
    add_node("Node 1", 0, 0);
    add_node("Node 2", 10, 0);
    add_node("Node 3", 20, 0);
    add_node("Node 4", 30, 0);
    add_node("Node 5", 40, 0);
    add_link("Link 1", 1, 2);
    add_link("Link 2", 2, 3);
    add_link("Link 3", 3, 4);
    add_link("Link 4", 4, 5);
    int x = 0;
    int y = 0;
    for (int i = 0; i < num_nodes; i++) {
        draw_node(i+1);
        x += 10;
    }
    printf("\n");
    for (int i = 0; i < num_links; i++) {
        draw_link(i+1);
        x += 10;
    }
    return 0;
}