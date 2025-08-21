//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void usage() {
    printf("Usage: subnet [network address] [subnet mask]\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        usage();
        return 1;
    }

    struct in_addr network, mask;
    if (inet_aton(argv[1], &network) == 0) {
        printf("Invalid network address.\n");
        return 1;
    }

    if (inet_aton(argv[2], &mask) == 0) {
        printf("Invalid subnet mask.\n");
        return 1;
    }

    uint32_t network_bits = ntohl(network.s_addr);
    uint32_t mask_bits = ntohl(mask.s_addr);
    uint32_t prefix_length = 0;

    for (int i = 0; i < 32; i++) {
        if ((mask_bits >> i) & 1) {
            prefix_length++;
        }
    }

    uint32_t subnet_bits = network_bits & mask_bits;
    uint32_t broadcast_bits = network_bits | ~mask_bits;

    struct in_addr subnet;
    subnet.s_addr = htonl(subnet_bits);

    struct in_addr broadcast;
    broadcast.s_addr = htonl(broadcast_bits);

    printf("Network address: %s\n", inet_ntoa(network));
    printf("Subnet mask: %s\n", inet_ntoa(mask));
    printf("Prefix length: %d\n", prefix_length);
    printf("Subnet address: %s\n", inet_ntoa(subnet));
    printf("Broadcast address: %s\n", inet_ntoa(broadcast));
    printf("Available hosts: %d\n", pow(2, 32 - prefix_length) - 2);

    return 0;
}