//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_IP_LENGTH 16
#define MAX_MASK_LENGTH 16

typedef struct {
    char ip[MAX_IP_LENGTH];
    char mask[MAX_MASK_LENGTH];
    unsigned int ip_int;
    unsigned int mask_int;
    unsigned int network_int;
    unsigned int broadcast_int;
    unsigned int num_hosts;
    unsigned int prefix_length;
} subnet_info;

int get_ip_int(char *ip) {
    unsigned int ip_int = 0;
    char *token;
    char *delimiters = ".";
    token = strtok(ip, delimiters);
    while (token != NULL) {
        ip_int <<= 8;
        ip_int += atoi(token);
        token = strtok(NULL, delimiters);
    }
    return ip_int;
}

int get_mask_int(char *mask) {
    unsigned int mask_int = 0;
    char *token;
    char *delimiters = ".";
    token = strtok(mask, delimiters);
    while (token != NULL) {
        mask_int <<= 8;
        mask_int += atoi(token);
        token = strtok(NULL, delimiters);
    }
    return mask_int;
}

void calculate_subnet_info(subnet_info *subnet) {
    subnet->ip_int = get_ip_int(subnet->ip);
    subnet->mask_int = get_mask_int(subnet->mask);
    subnet->network_int = subnet->ip_int & subnet->mask_int;
    subnet->broadcast_int = subnet->network_int | ~subnet->mask_int;
    subnet->num_hosts = pow(2, 32 - subnet->prefix_length) - 2;
}

void print_subnet_info(subnet_info *subnet) {
    printf("IP address: %s\n", subnet->ip);
    printf("Subnet mask: %s\n", subnet->mask);
    printf("Network address: %s\n", subnet->network_int);
    printf("Broadcast address: %s\n", subnet->broadcast_int);
    printf("Number of hosts: %u\n", subnet->num_hosts);
    printf("Prefix length: %u\n", subnet->prefix_length);
}

int main() {
    subnet_info subnet;
    printf("Enter the IP address and subnet mask:");
    scanf("%s %s", subnet.ip, subnet.mask);
    calculate_subnet_info(&subnet);
    printf("\n\n");
    print_subnet_info(&subnet);
    return 0;
}