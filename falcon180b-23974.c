//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORK_SIZE 32
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNETS 64

typedef struct {
    int size;
    char *name;
    int num_subnets;
    struct subnet *subnets[MAX_SUBNETS];
} network;

typedef struct {
    int size;
    char *name;
    int num_hosts;
    int first_host;
    int last_host;
} subnet;

void create_network(network *net, char *name, int size) {
    net->size = size;
    net->name = strdup(name);
    net->num_subnets = 0;
    net->subnets[0] = NULL;
}

void add_subnet(network *net, char *name, int size) {
    if (net->num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }
    subnet *sub = malloc(sizeof(subnet));
    sub->size = size;
    sub->name = strdup(name);
    sub->num_hosts = (int)pow(2, (double)size) - 2;
    sub->first_host = 1;
    sub->last_host = sub->num_hosts;
    net->subnets[net->num_subnets++] = sub;
}

void print_network(network *net) {
    printf("Network: %s\n", net->name);
    printf("Size: %d\n", net->size);
    printf("Subnets:\n");
    for (int i = 0; i < net->num_subnets; i++) {
        subnet *sub = net->subnets[i];
        printf("- %s (%d hosts)\n", sub->name, sub->num_hosts);
    }
}

int main() {
    network net;
    create_network(&net, "Surrealist Subnet", 8);
    add_subnet(&net, "Dali's Dream", 6);
    add_subnet(&net, "Magritte's Mystery", 7);
    add_subnet(&net, "Kahlo's Kingdom", 6);
    print_network(&net);
    return 0;
}