//Code Llama-13B DATASET v1.0 Category: Subnet Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_INPUT_LENGTH 256

int main() {
    char ip_address[MAX_INPUT_LENGTH];
    char subnet_mask[MAX_INPUT_LENGTH];
    char broadcast_address[MAX_INPUT_LENGTH];
    char network_address[MAX_INPUT_LENGTH];
    char network_class[MAX_INPUT_LENGTH];

    printf("Enter the IP address: ");
    fgets(ip_address, MAX_INPUT_LENGTH, stdin);
    printf("Enter the subnet mask: ");
    fgets(subnet_mask, MAX_INPUT_LENGTH, stdin);

    // Convert IP address to binary
    unsigned int ip_address_bin = inet_addr(ip_address);

    // Convert subnet mask to binary
    unsigned int subnet_mask_bin = inet_addr(subnet_mask);

    // Calculate broadcast address
    unsigned int broadcast_address_bin = (ip_address_bin | ~subnet_mask_bin);

    // Calculate network address
    unsigned int network_address_bin = (ip_address_bin & subnet_mask_bin);

    // Convert binary to IP address
    inet_ntop(AF_INET, &broadcast_address_bin, broadcast_address, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &network_address_bin, network_address, INET_ADDRSTRLEN);

    // Determine network class
    if (ip_address_bin <= 0x0000007F) {
        strcpy(network_class, "A");
    } else if (ip_address_bin <= 0x00003FFF) {
        strcpy(network_class, "B");
    } else if (ip_address_bin <= 0x0000FFFF) {
        strcpy(network_class, "C");
    } else if (ip_address_bin <= 0x00000000) {
        strcpy(network_class, "D");
    } else if (ip_address_bin <= 0x00000000) {
        strcpy(network_class, "E");
    } else {
        strcpy(network_class, "Unknown");
    }

    // Print results
    printf("IP address: %s\n", ip_address);
    printf("Subnet mask: %s\n", subnet_mask);
    printf("Broadcast address: %s\n", broadcast_address);
    printf("Network address: %s\n", network_address);
    printf("Network class: %s\n", network_class);

    return 0;
}