//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_HOSTS 100

typedef struct {
    char *ip_address;
    char *hostname;
} host_t;

typedef struct {
    host_t hosts[MAX_HOSTS];
    int num_hosts;
} network_t;

void add_host(network_t *network, char *ip_address, char *hostname) {
    if (network->num_hosts < MAX_HOSTS) {
        host_t *host = &network->hosts[network->num_hosts++];
        host->ip_address = strdup(ip_address);
        host->hostname = strdup(hostname);
    }
}

void print_network(network_t *network) {
    for (int i = 0; i < network->num_hosts; i++) {
        printf("%s (%s)\n", network->hosts[i].hostname, network->hosts[i].ip_address);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <network file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *network_file = fopen(argv[1], "r");
    if (network_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    network_t network;
    network.num_hosts = 0;

    char line[1024];
    while (fgets(line, sizeof(line), network_file)) {
        char *ip_address = strtok(line, " ");
        char *hostname = strtok(NULL, " ");
        if (ip_address != NULL && hostname != NULL) {
            add_host(&network, ip_address, hostname);
        }
    }

    fclose(network_file);

    print_network(&network);

    return EXIT_SUCCESS;
}