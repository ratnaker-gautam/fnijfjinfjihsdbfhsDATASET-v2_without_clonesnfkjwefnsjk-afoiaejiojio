//MISTRAL-7B DATASET v1.0 Category: Subnet Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_LINE 256
#define IP_SIZE 16

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

char *ip_to_str(const void *ip) {
    static char str[MAX_LINE];
    inet_ntop(AF_INET, ip, str, MAX_LINE);
    return str;
}

void parse_args(int argc, char *argv[], unsigned int *ip, unsigned int *mask) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS> <SUBNET_MASK>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    *ip = inet_addr(argv[1]);
    *mask = inet_addr(argv[2]);
}

void print_results(const char *ip_str, const char *mask_str, unsigned int netid, unsigned int broadcast) {
    printf("\nSubnet Love Calculation for %s and %s:\n", ip_str, mask_str);
    printf("-------------------------------------------------\n");
    printf("Network Address: %s\n", ip_to_str(&netid));
    printf("Usable Network Addresses: %s - %s\n", ip_to_str(&netid + 1), ip_to_str(ntohl(broadcast) & htonl(~0xFFFFFFFF)));
    printf("Broadcast Address: %s\n", ip_to_str(&broadcast));
}

int main(int argc, char *argv[]) {
    unsigned int ip, mask;

    parse_args(argc, argv, &ip, &mask);

    unsigned int netid = ip & mask;
    unsigned int broadcast = netid | ~(unsigned int)0xFFFFFFFF;

    print_results(ip_to_str(&ip), ip_to_str(&mask), netid, broadcast);

    return EXIT_SUCCESS;
}