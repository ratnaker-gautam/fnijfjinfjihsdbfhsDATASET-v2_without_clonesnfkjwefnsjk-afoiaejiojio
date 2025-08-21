//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_HOPS 30
#define MAX_NODES 100

struct node {
    char ip[16];
    int hops;
    struct node *next;
};

struct graph {
    struct node *nodes[MAX_NODES];
    int num_nodes;
};

int add_node(struct graph *graph, char *ip, int hops) {
    if (graph->num_nodes >= MAX_NODES) {
        return -1;
    }
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) {
        return -1;
    }
    strcpy(new_node->ip, ip);
    new_node->hops = hops;
    new_node->next = NULL;
    graph->nodes[graph->num_nodes++] = new_node;
    return 0;
}

int find_node(struct graph *graph, char *ip) {
    for (int i = 0; i < graph->num_nodes; i++) {
        if (strcmp(graph->nodes[i]->ip, ip) == 0) {
            return i;
        }
    }
    return -1;
}

int map_network(struct graph *graph, char *ip, int hops) {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        return -1;
    }
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(33434);
    addr.sin_addr.s_addr = inet_addr(ip);
    int n = sendto(sockfd, "ping", 4, 0, (struct sockaddr *)&addr, sizeof(addr));
    if (n < 0) {
        return -1;
    }
    char buf[1024];
    n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&addr, &addr);
    if (n < 0) {
        return -1;
    }
    char *ptr = buf;
    while (*ptr != '\0') {
        char *ip = strtok(ptr, " ");
        if (ip != NULL) {
            int idx = find_node(graph, ip);
            if (idx == -1) {
                add_node(graph, ip, hops + 1);
            } else if (graph->nodes[idx]->hops > hops + 1) {
                graph->nodes[idx]->hops = hops + 1;
            }
        }
        ptr += strlen(ip) + 1;
    }
    close(sockfd);
    return 0;
}

void print_graph(struct graph *graph) {
    for (int i = 0; i < graph->num_nodes; i++) {
        printf("%s %d\n", graph->nodes[i]->ip, graph->nodes[i]->hops);
    }
}

int main() {
    struct graph graph;
    memset(&graph, 0, sizeof(graph));
    map_network(&graph, "192.168.1.1", 0);
    print_graph(&graph);
    return 0;
}