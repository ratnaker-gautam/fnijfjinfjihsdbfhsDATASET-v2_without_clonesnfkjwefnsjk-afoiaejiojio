//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <stdbool.h>
#include <arpa/inet.h>

struct host {
    char *ip_addr;
    char *mac_addr;
    struct host *next;
};

struct network {
    struct host *hosts;
    int num_hosts;
};

struct network *create_network() {
    struct network *net = malloc(sizeof(struct network));
    if (!net) {
        perror("malloc");
        return NULL;
    }
    net->hosts = NULL;
    net->num_hosts = 0;
    return net;
}

void free_network(struct network *net) {
    struct host *host = net->hosts;
    while (host) {
        struct host *next = host->next;
        free(host->ip_addr);
        free(host->mac_addr);
        free(host);
        host = next;
    }
    free(net);
}

int add_host_to_network(struct network *net, char *ip_addr, char *mac_addr) {
    struct host *new_host = malloc(sizeof(struct host));
    if (!new_host) {
        perror("malloc");
        return -1;
    }
    new_host->ip_addr = strdup(ip_addr);
    if (!new_host->ip_addr) {
        perror("strdup");
        free(new_host);
        return -1;
    }
    new_host->mac_addr = strdup(mac_addr);
    if (!new_host->mac_addr) {
        perror("strdup");
        free(new_host->ip_addr);
        free(new_host);
        return -1;
    }
    new_host->next = net->hosts;
    net->hosts = new_host;
    net->num_hosts++;
    return 0;
}

void print_network(struct network *net) {
    struct host *host = net->hosts;
    while (host) {
        printf("%s (%s)\n", host->ip_addr, host->mac_addr);
        host = host->next;
    }
}

int main() {
    struct network *net = create_network();
    if (!net) {
        return EXIT_FAILURE;
    }

    // Add some hosts to the network
    add_host_to_network(net, "192.168.1.1", "00:11:22:33:44:55");
    add_host_to_network(net, "192.168.1.2", "00:11:22:33:44:56");
    add_host_to_network(net, "192.168.1.3", "00:11:22:33:44:57");

    // Print the network
    print_network(net);

    // Free the network
    free_network(net);

    return EXIT_SUCCESS;
}