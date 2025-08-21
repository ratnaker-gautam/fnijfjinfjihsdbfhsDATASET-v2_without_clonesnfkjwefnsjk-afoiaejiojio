//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>

#define MAX_NODES 1024
#define MAX_LINKS 65535

typedef struct node {
    int id;
    char *hostname;
    struct sockaddr_in addr;
} node_t;

typedef struct link {
    int id;
    node_t *node1;
    node_t *node2;
    int weight;
} link_t;

typedef struct graph {
    int num_nodes;
    int num_links;
    node_t nodes[MAX_NODES];
    link_t links[MAX_LINKS];
} graph_t;

void init_graph(graph_t *graph) {
    graph->num_nodes = 0;
    graph->num_links = 0;
}

void add_node(graph_t *graph, node_t *node) {
    graph->nodes[graph->num_nodes++] = *node;
}

void add_link(graph_t *graph, link_t *link) {
    graph->links[graph->num_links++] = *link;
}

void print_graph(graph_t *graph) {
    int i;

    printf("Nodes:\n");
    for (i = 0; i < graph->num_nodes; i++) {
        printf("%d: %s (%s)\n", graph->nodes[i].id, graph->nodes[i].hostname, inet_ntoa(graph->nodes[i].addr.sin_addr));
    }

    printf("\nLinks:\n");
    for (i = 0; i < graph->num_links; i++) {
        printf("%d: %d - %d (%d)\n", graph->links[i].id, graph->links[i].node1->id, graph->links[i].node2->id, graph->links[i].weight);
    }
}

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];
    int i;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(54321);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        return 1;
    }

    graph_t graph;
    init_graph(&graph);

    while (1) {
        int n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&servaddr, &i);
        if (n < 0) {
            perror("recvfrom");
            continue;
        }

        buf[n] = '\0';

        char *line = strtok(buf, "\n");
        while (line != NULL) {
            char *hostname = strtok(line, ":");
            char *addr = strtok(NULL, ":");
            int weight = atoi(strtok(NULL, ":"));

            node_t node;
            node.hostname = strdup(hostname);
            node.addr.sin_family = AF_INET;
            node.addr.sin_addr.s_addr = inet_addr(addr);
            node.addr.sin_port = htons(54321);

            add_node(&graph, &node);

            link_t link;
            link.node1 = &node;
            link.node2 = NULL;
            link.weight = weight;

            add_link(&graph, &link);

            line = strtok(NULL, "\n");
        }

        print_graph(&graph);
    }

    close(sockfd);

    return 0;
}