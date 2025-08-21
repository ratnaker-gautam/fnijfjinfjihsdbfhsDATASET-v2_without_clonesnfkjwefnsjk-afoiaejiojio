//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s <IP address> <subnet mask> <gateway>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    char *subnet_mask = argv[2];
    char *gateway = argv[3];

    struct in_addr ip, mask, gw;

    if (inet_pton(AF_INET, ip_address, &ip) <= 0) {
        error_handling("Invalid IP address");
    }

    if (inet_pton(AF_INET, subnet_mask, &mask) <= 0) {
        error_handling("Invalid subnet mask");
    }

    if (inet_pton(AF_INET, gateway, &gw) <= 0) {
        error_handling("Invalid gateway");
    }

    char broadcast_address[BUFFER_SIZE];
    sprintf(broadcast_address, "%.2x%.2x%.2x%.2x", (ip.s_addr & mask.s_addr) | ~mask.s_addr);

    printf("IP address: %s\n", inet_ntoa(ip));
    printf("Subnet mask: %s\n", inet_ntoa(mask));
    printf("Gateway: %s\n", inet_ntoa(gw));
    printf("Broadcast address: %s\n", broadcast_address);

    return 0;
}

void error_handling(char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(1);
}