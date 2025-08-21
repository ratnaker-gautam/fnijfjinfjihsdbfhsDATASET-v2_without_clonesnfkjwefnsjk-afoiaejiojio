//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_IP_LENGTH 16
#define MAX_SUBNET_LENGTH 3

void print_usage() {
    printf("Subnet Calculator\n");
    printf("Usage: ./subnet_calculator <IP_Address> <Subnet_Mask>\n");
    printf("Example: ./subnet_calculator 192.168.1.10 255.255.255.0\n");
}

int validate_ip(const char* ip) {
    struct sockaddr_in sa;
    return inet_pton(AF_INET, ip, &(sa.sin_addr)) != 0;
}

int validate_subnet(const char* subnet) {
    struct sockaddr_in sa;
    return inet_pton(AF_INET, subnet, &(sa.sin_addr)) != 0;
}

void calculate_subnet(const char* ip, const char* subnet) {
    struct in_addr ip_addr, subnet_addr, network_addr, host_mask_addr;
    
    inet_pton(AF_INET, ip, &ip_addr);
    inet_pton(AF_INET, subnet, &subnet_addr);
    
    network_addr.s_addr = ip_addr.s_addr & subnet_addr.s_addr;
    host_mask_addr.s_addr = ~subnet_addr.s_addr;
    
    printf("IP Address: %s\n", ip);
    printf("Subnet Mask: %s\n", subnet);
    printf("Network Address: %s\n", inet_ntoa(network_addr));
    printf("Broadcast Address: %s\n", inet_ntoa((struct in_addr){ network_addr.s_addr | host_mask_addr.s_addr }));
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        print_usage();
        return EXIT_FAILURE;
    }

    const char* ip = argv[1];
    const char* subnet = argv[2];

    if (!validate_ip(ip)) {
        fprintf(stderr, "Error: Invalid IP address '%s'\n", ip);
        return EXIT_FAILURE;
    }

    if (!validate_subnet(subnet)) {
        fprintf(stderr, "Error: Invalid subnet mask '%s'\n", subnet);
        return EXIT_FAILURE;
    }

    calculate_subnet(ip, subnet);
    
    return EXIT_SUCCESS;
}