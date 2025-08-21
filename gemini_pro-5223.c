//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_IP_ADDR_LEN 16

struct subnet_calc_result {
    char ip_addr[MAX_IP_ADDR_LEN];
    char subnet_mask[MAX_IP_ADDR_LEN];
    int num_hosts;
};

void print_usage(char *program_name) {
    printf("Usage: %s <IP address> <subnet mask>\n", program_name);
    printf("Example: %s 192.168.1.0 255.255.255.0\n", program_name);
}

int is_valid_ip_address(char *ip_addr) {
    struct in_addr addr;
    return inet_pton(AF_INET, ip_addr, &addr) != 0;
}

int is_valid_subnet_mask(char *subnet_mask) {
    struct in_addr addr;
    return inet_pton(AF_INET, subnet_mask, &addr) != 0 && (addr.s_addr & htonl(0xFFFFFFFF)) == htonl(0xFFFFFFFF);
}

int get_num_hosts(char *subnet_mask) {
    struct in_addr addr;
    inet_pton(AF_INET, subnet_mask, &addr);
    return ntohl(addr.s_addr) ^ 0xFFFFFFFF;
}

struct subnet_calc_result calculate_subnet(char *ip_addr, char *subnet_mask) {
    struct subnet_calc_result result;
    struct in_addr ip, mask;
    inet_pton(AF_INET, ip_addr, &ip);
    inet_pton(AF_INET, subnet_mask, &mask);
    ip.s_addr &= mask.s_addr;
    inet_ntop(AF_INET, &ip.s_addr, result.ip_addr, MAX_IP_ADDR_LEN);
    inet_ntop(AF_INET, &mask.s_addr, result.subnet_mask, MAX_IP_ADDR_LEN);
    result.num_hosts = get_num_hosts(subnet_mask);
    return result;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (!is_valid_ip_address(argv[1])) {
        printf("Invalid IP address: %s\n", argv[1]);
        return EXIT_FAILURE;
    }
    if (!is_valid_subnet_mask(argv[2])) {
        printf("Invalid subnet mask: %s\n", argv[2]);
        return EXIT_FAILURE;
    }
    struct subnet_calc_result result = calculate_subnet(argv[1], argv[2]);
    printf("IP address: %s\n", result.ip_addr);
    printf("Subnet mask: %s\n", result.subnet_mask);
    printf("Number of hosts: %d\n", result.num_hosts);
    return EXIT_SUCCESS;
}