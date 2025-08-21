//MISTRAL-7B DATASET v1.0 Category: Subnet Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct subnet {
    unsigned int ip;
    unsigned int mask;
    unsigned int network;
    unsigned int broadcast;
    unsigned int hosts;
};

void parse_input(char *input, struct subnet *subnet) {
    char *token;
    char delimiter[] = ".";

    token = strtok(input, delimiter);
    subnet->ip = atoi(token);

    token = strtok(NULL, delimiter);
    subnet->ip += (atoi(token) << 8);

    token = strtok(NULL, delimiter);
    subnet->ip += (atoi(token) << 16);

    token = strtok(NULL, delimiter);
    subnet->mask = atoi(token);

    calculate_subnet_values(subnet);
}

void calculate_subnet_values(struct subnet *subnet) {
    unsigned int net_bits, net_value, broadcast_value, hosts_value;

    net_bits = 32 - subnet->mask;
    net_value = subnet->ip & (~((1 << net_bits) - 1));
    broadcast_value = net_value | ((1 << net_bits) - 1);

    subnet->network = net_value;
    subnet->broadcast = broadcast_value;
    hosts_value = broadcast_value - net_value - 1;

    subnet->hosts = hosts_value > 0 ? hosts_value : 0;
}

int main(int argc, char *argv[]) {
    struct subnet subnet;
    char input[100];

    if (argc != 2) {
        printf("Usage: %s <IP_address and subnet mask in dotted decimal>\n", argv[0]);
        return 1;
    }

    strcpy(input, argv[1]);
    parse_input(input, &subnet);

    printf("Input IP address: %u.%u.%u.%u\n", (unsigned int)(subnet.ip >> 24),
           (unsigned int)((subnet.ip >> 16) & 0xFF),
           (unsigned int)((subnet.ip >> 8) & 0xFF),
           (unsigned int)(subnet.ip & 0xFF));

    printf("Subnet mask: %u.%u.%u.%u\n", (unsigned int)(subnet.mask >> 24),
           (unsigned int)((subnet.mask >> 16) & 0xFF),
           (unsigned int)((subnet.mask >> 8) & 0xFF),
           (unsigned int)(subnet.mask & 0xFF));

    printf("\nCalculated values:\n");
    printf("Network address: %u.%u.%u.%u\n", (unsigned int)(subnet.network >> 24),
           (unsigned int)((subnet.network >> 16) & 0xFF),
           (unsigned int)((subnet.network >> 8) & 0xFF),
           (unsigned int)(subnet.network & 0xFF));

    printf("Broadcast address: %u.%u.%u.%u\n", (unsigned int)(subnet.broadcast >> 24),
           (unsigned int)((subnet.broadcast >> 16) & 0xFF),
           (unsigned int)((subnet.broadcast >> 8) & 0xFF),
           (unsigned int)(subnet.broadcast & 0xFF));

    printf("Usable hosts: %u\n", subnet.hosts);

    return 0;
}