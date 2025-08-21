//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_LINES 500
#define MAX_LINE_LENGTH 80

typedef struct node {
    char name[20];
    int num_connections;
    struct node *connections[MAX_NODES];
} Node;

typedef struct line {
    char text[MAX_LINE_LENGTH];
} Line;

Node nodes[MAX_NODES];
int num_nodes = 0;
Line lines[MAX_LINES];
int num_lines = 0;

void add_node(char *name) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return;
        }
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].num_connections = 0;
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

void add_connection(char *from, char *to) {
    int from_node = find_node(from);
    int to_node = find_node(to);
    if (from_node == -1 || to_node == -1) {
        printf("Invalid node name\n");
        return;
    }
    if (nodes[from_node].num_connections >= MAX_NODES) {
        printf("Node %s has too many connections\n", from);
        return;
    }
    nodes[from_node].connections[nodes[from_node].num_connections++] = &nodes[to_node];
}

void print_node(Node *node) {
    int i;
    printf("%s (%d connections): ", node->name, node->num_connections);
    for (i = 0; i < node->num_connections; i++) {
        printf("%s ", node->connections[i]->name);
    }
    printf("\n");
}

void print_line(Line *line) {
    printf("%s\n", line->text);
}

void print_map() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        print_node(&nodes[i]);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (line[0] == '#') {
            continue;
        }
        if (num_lines >= MAX_LINES) {
            printf("Too many lines\n");
            break;
        }
        Line *new_line = &lines[num_lines++];
        strcpy(new_line->text, line);
    }
    for (int i = 0; i < num_lines; i++) {
        char *from = strtok(lines[i].text, " ->");
        char *to = strtok(NULL, " ");
        add_node(from);
        add_node(to);
        add_connection(from, to);
    }
    print_map();
    return 0;
}