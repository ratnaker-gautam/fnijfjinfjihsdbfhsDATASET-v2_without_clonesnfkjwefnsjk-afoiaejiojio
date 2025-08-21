//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <arpa/inet.h>

#define MAX_SUBNET 32
#define IPV4_STR_LEN 16
#define MAX_NETWORKS 100

typedef struct {
    char network[IPV4_STR_LEN];
    char netmask[IPV4_STR_LEN];
    char broadcast[IPV4_STR_LEN];
    uint32_t ip_count;  // Number of usable IP addresses
} Subnet;

void calculate_subnet(const char *ip_str, const char *mask_str, Subnet *subnet) {
    struct sockaddr_in sa;
    int mask;
    
    // Convert IP and mask to binary
    if (inet_pton(AF_INET, ip_str, &(sa.sin_addr)) != 1) {
        perror("Error converting IP address");
        exit(EXIT_FAILURE);
    }
    if (inet_pton(AF_INET, mask_str, &(sa.sin_addr)) != 1) {
        perror("Error converting netmask");
        exit(EXIT_FAILURE);
    }
    
    // Calculate the network address
    uint32_t ip = ntohl(sa.sin_addr.s_addr);
    uint32_t mask_bin = ntohl(sa.sin_addr.s_addr);
    
    uint32_t network = ip & mask_bin;
    uint32_t broadcast = network | ~mask_bin;

    // Fill the subnet structure
    snprintf(subnet->network, IPV4_STR_LEN, "%u.%u.%u.%u",
             (network >> 24) & 0xFF, (network >> 16) & 0xFF,
             (network >> 8) & 0xFF, network & 0xFF);
             
    snprintf(subnet->netmask, IPV4_STR_LEN, "%u.%u.%u.%u",
             (mask_bin >> 24) & 0xFF, (mask_bin >> 16) & 0xFF,
             (mask_bin >> 8) & 0xFF, mask_bin & 0xFF);
             
    snprintf(subnet->broadcast, IPV4_STR_LEN, "%u.%u.%u.%u",
             (broadcast >> 24) & 0xFF, (broadcast >> 16) & 0xFF,
             (broadcast >> 8) & 0xFF, broadcast & 0xFF);
             
    // Calculate number of usable IP addresses
    subnet->ip_count = (broadcast - network - 1);
}

void print_subnet_info(Subnet *subnet) {
    printf("Network Address: %s\n", subnet->network);
    printf("Netmask: %s\n", subnet->netmask);
    printf("Broadcast Address: %s\n", subnet->broadcast);
    printf("Usable IP Addresses: %u\n", subnet->ip_count);
}

int main() {
    char ip_input[IPV4_STR_LEN];
    char mask_input[IPV4_STR_LEN];
    Subnet subnet_array[MAX_NETWORKS];
    int subnet_count = 0;

    printf("Welcome to the C Subnet Calculator!\n");
    
    while (1) {
        printf("Enter an IP address (or 'exit' to quit): ");
        fgets(ip_input, IPV4_STR_LEN, stdin);
        if (strncmp(ip_input, "exit", 4) == 0) {
            break;
        }
        ip_input[strcspn(ip_input, "\n")] = 0; // Remove the newline character

        printf("Enter a Netmask: ");
        fgets(mask_input, IPV4_STR_LEN, stdin);
        mask_input[strcspn(mask_input, "\n")] = 0; // Remove the newline character
        
        calculate_subnet(ip_input, mask_input, &subnet_array[subnet_count]);
        print_subnet_info(&subnet_array[subnet_count]);
        
        subnet_count++;
        if (subnet_count >= MAX_NETWORKS) {
            printf("Max networks reached!\n");
            break;
        }
    }
    
    printf("Exiting the calculator. Thank you!\n");
    return 0;
}