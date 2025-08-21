//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IP_LENGTH 16
#define MAX_SUBNET_LENGTH 3

// Function to split the IP address into four integer parts
void split_ip(const char *ip, int *parts) {
    char *token;
    char ip_copy[MAX_IP_LENGTH];
    strcpy(ip_copy, ip);
    
    token = strtok(ip_copy, ".");
    for (int i = 0; token != NULL && i < 4; i++) {
        parts[i] = atoi(token);
        token = strtok(NULL, ".");
    }
}

// Function to calculate the network address
void calculate_network_address(int *ip_parts, int *subnet_parts, int *network_parts) {
    for (int i = 0; i < 4; i++) {
        network_parts[i] = ip_parts[i] & subnet_parts[i];
    }
}

// Function to calculate the broadcast address
void calculate_broadcast_address(int *network_parts, int *subnet_parts, int *broadcast_parts) {
    for (int i = 0; i < 4; i++) {
        broadcast_parts[i] = network_parts[i] | (~subnet_parts[i] & 0xFF);
    }
}

// Function to count available hosts
int calculate_available_hosts(int *subnet_parts) {
    int zeros_count = 0;
    for (int i = 0; i < 4; i++) {
        unsigned char mask = subnet_parts[i];
        for (int j = 0; j < 8; j++) {
            if (!(mask & (1 << (7 - j)))) {
                zeros_count++;
            }
        }
    }
    return (1 << zeros_count) - 2; // Subtracting network and broadcast address
}

int main() {
    char ip[MAX_IP_LENGTH];
    char subnet_mask[MAX_SUBNET_LENGTH];
    int ip_parts[4], subnet_parts[4], network_parts[4], broadcast_parts[4];
    
    // Input IP address
    printf("Enter IP address (e.g., 192.168.1.1): ");
    fgets(ip, sizeof(ip), stdin);
    ip[strcspn(ip, "\n")] = 0; // Remove newline character

    // Input subnet mask
    printf("Enter Subnet Mask (e.g., 255.255.255.0): ");
    fgets(subnet_mask, sizeof(subnet_mask), stdin);
    subnet_mask[strcspn(subnet_mask, "\n")] = 0; // Remove newline character

    // Split IP and Subnet Mask
    split_ip(ip, ip_parts);
    split_ip(subnet_mask, subnet_parts);
    
    // Calculate Network Address
    calculate_network_address(ip_parts, subnet_parts, network_parts);
    
    // Calculate Broadcast Address
    calculate_broadcast_address(network_parts, subnet_parts, broadcast_parts);
    
    // Calculate Available Hosts
    int available_hosts = calculate_available_hosts(subnet_parts);

    // Output the results
    printf("\nResults:\n");
    printf("IP Address: %s\n", ip);
    printf("Subnet Mask: %s\n", subnet_mask);
    
    printf("Network Address: %d.%d.%d.%d\n", network_parts[0], network_parts[1], network_parts[2], network_parts[3]);
    printf("Broadcast Address: %d.%d.%d.%d\n", broadcast_parts[0], broadcast_parts[1], broadcast_parts[2], broadcast_parts[3]);
    printf("Available Hosts: %d\n", available_hosts);

    return 0;
}