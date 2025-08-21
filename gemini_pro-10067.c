//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_NODES 100
#define MAX_LINKS 1000

struct node {
    int id;
    char *ip;
    int num_links;
    struct link *links;
};

struct link {
    int id;
    struct node *node1;
    struct node *node2;
};

struct topology {
    int num_nodes;
    int num_links;
    struct node *nodes;
    struct link *links;
};

struct topology *create_topology(int num_nodes, int num_links) {
    struct topology *topology = malloc(sizeof(struct topology));
    topology->num_nodes = num_nodes;
    topology->num_links = num_links;
    topology->nodes = malloc(sizeof(struct node) * num_nodes);
    topology->links = malloc(sizeof(struct link) * num_links);
    return topology;
}

void destroy_topology(struct topology *topology) {
    for (int i = 0; i < topology->num_nodes; i++) {
        free(topology->nodes[i].ip);
        free(topology->nodes[i].links);
    }
    free(topology->nodes);
    free(topology->links);
    free(topology);
}

int add_node(struct topology *topology, int id, char *ip) {
    if (topology->num_nodes >= MAX_NODES) {
        return -1;
    }
    struct node *node = &topology->nodes[topology->num_nodes++];
    node->id = id;
    node->ip = strdup(ip);
    node->num_links = 0;
    node->links = NULL;
    return 0;
}

int add_link(struct topology *topology, int id, int node1_id, int node2_id) {
    if (topology->num_links >= MAX_LINKS) {
        return -1;
    }
    struct link *link = &topology->links[topology->num_links++];
    link->id = id;
    link->node1 = &topology->nodes[node1_id];
    link->node2 = &topology->nodes[node2_id];
    link->node1->num_links++;
    link->node2->num_links++;
    return 0;
}

void print_topology(struct topology *topology) {
    printf("Topology:\n");
    for (int i = 0; i < topology->num_nodes; i++) {
        struct node *node = &topology->nodes[i];
        printf("Node %d (%s):\n", node->id, node->ip);
        for (int j = 0; j < node->num_links; j++) {
            struct link *link = &node->links[j];
            printf("  Link %d to Node %d\n", link->id, link->node2->id);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s topology_file\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening topology file");
        return 1;
    }

    int num_nodes, num_links;
    fscanf(fp, "%d %d", &num_nodes, &num_links);

    struct topology *topology = create_topology(num_nodes, num_links);

    char ip[INET_ADDRSTRLEN];
    for (int i = 0; i < num_nodes; i++) {
        int id;
        fscanf(fp, "%d %s", &id, ip);
        add_node(topology, id, ip);
    }

    int node1_id, node2_id;
    for (int i = 0; i < num_links; i++) {
        int id;
        fscanf(fp, "%d %d %d", &id, &node1_id, &node2_id);
        add_link(topology, id, node1_id, node2_id);
    }

    fclose(fp);

    print_topology(topology);

    destroy_topology(topology);

    return 0;
}