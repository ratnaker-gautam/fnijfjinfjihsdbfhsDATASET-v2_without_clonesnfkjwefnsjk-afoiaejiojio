//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <netdb.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    char ip[INET_ADDRSTRLEN];
    struct Node* neighbors[MAX_NODES];
    int neighbor_count;
} Node;

Node* nodes[MAX_NODES];
int node_count = 0;

void initialize_network() {
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i] = NULL;
    }
}

void add_node(const char* name, const char* ip) {
    if (node_count >= MAX_NODES) {
        printf("Max node count reached!\n");
        return;
    }

    Node* new_node = (Node*)malloc(sizeof(Node));
    strcpy(new_node->name, name);
    strcpy(new_node->ip, ip);
    new_node->neighbor_count = 0;
    
    nodes[node_count++] = new_node;
}

void add_edge(const char* name1, const char* name2) {
    Node* node1 = NULL;
    Node* node2 = NULL;

    for (int i = 0; i < node_count; i++) {
        if (strcmp(nodes[i]->name, name1) == 0) {
            node1 = nodes[i];
        }
        if (strcmp(nodes[i]->name, name2) == 0) {
            node2 = nodes[i];
        }
    }

    if (node1 && node2 && node1->neighbor_count < MAX_NODES && node2->neighbor_count < MAX_NODES) {
        node1->neighbors[node1->neighbor_count++] = node2;
        node2->neighbors[node2->neighbor_count++] = node1; // Undirected edge
    } else {
        printf("Failed to add edge between %s and %s\n", name1, name2);
    }
}

void display_network() {
    for (int i = 0; i < node_count; i++) {
        Node* node = nodes[i];
        printf("Node %s (IP: %s) has neighbors: ", node->name, node->ip);
        for (int j = 0; j < node->neighbor_count; j++) {
            printf("%s ", node->neighbors[j]->name);
        }
        printf("\n");
    }
}

void free_network() {
    for (int i = 0; i < node_count; i++) {
        free(nodes[i]);
    }
}

void get_local_ip(char* ip_buffer) {
    struct ifaddrs* ifaddr;
    if (getifaddrs(&ifaddr) == -1) {
        perror("getifaddrs");
        exit(EXIT_FAILURE);
    }

    for (struct ifaddrs* ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
        if (ifa->ifa_addr && ifa->ifa_addr->sa_family == AF_INET) {
            getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), ip_buffer, INET_ADDRSTRLEN, NULL, 0, NI_NUMERICHOST);
            break;
        }
    }

    freeifaddrs(ifaddr);
}

int main() {
    initialize_network();
    
    char local_ip[INET_ADDRSTRLEN];
    get_local_ip(local_ip);
    
    add_node("Router1", local_ip);
    add_node("Switch1", "192.168.1.2");
    add_node("PC1", "192.168.1.3");
    add_node("PC2", "192.168.1.4");
    
    add_edge("Router1", "Switch1");
    add_edge("Switch1", "PC1");
    add_edge("Switch1", "PC2");
    
    display_network();
    
    free_network();
    return 0;
}