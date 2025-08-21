//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000
#define MAX_LINKS 10000

typedef struct {
    char name[20];
    int type; // 0 for voltage source, 1 for resistor, 2 for capacitor, 3 for inductor
    double value;
    int node1;
    int node2;
} Component;

typedef struct {
    double v;
    double i;
} Node;

typedef struct {
    int from;
    int to;
    double value;
} Link;

Component components[MAX_COMPONENTS];
Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_components = 0;
int num_nodes = 0;
int num_links = 0;

void add_component(char* name, int type, double value) {
    components[num_components].name[0] = '\0';
    strcpy(components[num_components].name, name);
    components[num_components].type = type;
    components[num_components].value = value;
    num_components++;
}

void add_node(int node_num) {
    nodes[num_nodes].v = 0;
    nodes[num_nodes].i = 0;
    num_nodes++;
}

void add_link(int from, int to, double value) {
    links[num_links].from = from;
    links[num_links].to = to;
    links[num_links].value = value;
    num_links++;
}

void connect_components(int c1, int c2) {
    int n1 = components[c1].node1;
    int n2 = components[c2].node1;
    int link_index = -1;
    for (int i = 0; i < num_links; i++) {
        if (links[i].from == n1 && links[i].to == n2) {
            link_index = i;
            break;
        }
    }
    if (link_index == -1) {
        add_link(n1, n2, 0);
    }
}

void solve_circuit() {
    for (int i = 0; i < num_links; i++) {
        int from_node = links[i].from;
        int to_node = links[i].to;
        double value = links[i].value;
        nodes[from_node].v -= value;
        nodes[to_node].v += value;
    }
    for (int i = 0; i < num_nodes; i++) {
        double sum = 0;
        for (int j = 0; j < num_links; j++) {
            if (links[j].from == i || links[j].to == i) {
                sum += links[j].value;
            }
        }
        nodes[i].i = sum;
    }
}

int main() {
    add_component("V1", 0, 5);
    add_component("R1", 1, 100);
    add_component("C1", 2, 1e-6);
    add_component("L1", 3, 1e-3);
    add_node(0);
    add_node(1);
    connect_components(0, 1);
    add_link(0, 1, 1e-3);
    solve_circuit();
    printf("Node 0 voltage: %.4f\n", nodes[0].v);
    printf("Node 0 current: %.4f\n", nodes[0].i);
    return 0;
}