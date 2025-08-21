//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define NODE_NAME_LENGTH 20
#define CONFIG_FILE "config.txt"

typedef struct {
    int id;
    char name[NODE_NAME_LENGTH];
} Node;

typedef struct {
    int src;
    int dest;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void read_config_file() {
    FILE *fp;
    char line[100];
    char *token;
    int i = 0;

    if ((fp = fopen(CONFIG_FILE, "r")) == NULL) {
        printf("Error: could not open configuration file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL)
            continue;
        if (i == 0) {
            num_nodes = atoi(token);
        } else if (i == num_nodes + 1) {
            break;
        } else {
            strcpy(nodes[i].name, token);
            i++;
        }
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL)
            continue;
        if (i == 0) {
            num_edges = atoi(token);
        } else if (i == num_edges + 1) {
            break;
        } else {
            edges[i].src = atoi(token);
            token = strtok(NULL, " ");
            edges[i].dest = atoi(token);
            i++;
        }
    }

    fclose(fp);
}

void print_nodes() {
    int i;

    for (i = 0; i < num_nodes; i++) {
        printf("%d %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_edges() {
    int i;

    for (i = 0; i < num_edges; i++) {
        printf("%d %d\n", edges[i].src, edges[i].dest);
    }
}

int main() {
    read_config_file();
    print_nodes();
    print_edges();

    return 0;
}