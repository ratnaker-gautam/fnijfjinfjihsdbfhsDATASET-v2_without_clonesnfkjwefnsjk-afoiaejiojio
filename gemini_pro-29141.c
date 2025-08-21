//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <network address> <subnet mask> <host address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct in_addr network_addr, subnet_mask, host_addr;
    if (inet_aton(argv[1], &network_addr) == 0) {
        fprintf(stderr, "Invalid network address: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    if (inet_aton(argv[2], &subnet_mask) == 0) {
        fprintf(stderr, "Invalid subnet mask: %s\n", argv[2]);
        return EXIT_FAILURE;
    }

    if (inet_aton(argv[3], &host_addr) == 0) {
        fprintf(stderr, "Invalid host address: %s\n", argv[3]);
        return EXIT_FAILURE;
    }

    uint32_t network_bits = ntohl(network_addr.s_addr);
    uint32_t subnet_bits = ntohl(subnet_mask.s_addr);
    uint32_t host_bits = ntohl(host_addr.s_addr);

    if ((network_bits & subnet_bits) != network_bits) {
        fprintf(stderr, "Network address and subnet mask are not compatible\n");
        return EXIT_FAILURE;
    }

    uint32_t host_mask = ~subnet_bits;
    if ((host_bits & host_mask) != host_bits) {
        fprintf(stderr, "Host address and subnet mask are not compatible\n");
        return EXIT_FAILURE;
    }

    uint32_t broadcast_bits = network_bits | host_mask;
    struct in_addr broadcast_addr;
    broadcast_addr.s_addr = htonl(broadcast_bits);

    printf("Network address: %s\n", inet_ntoa(network_addr));
    printf("Subnet mask: %s\n", inet_ntoa(subnet_mask));
    printf("Host address: %s\n", inet_ntoa(host_addr));
    printf("Broadcast address: %s\n", inet_ntoa(broadcast_addr));

    return EXIT_SUCCESS;
}