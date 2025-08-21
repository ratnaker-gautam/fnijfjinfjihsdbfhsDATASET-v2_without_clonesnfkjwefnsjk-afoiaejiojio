//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_IP_LENGTH 16
#define MAX_MASK_LENGTH 3

void calculateSubnet(char *ipStr, char *maskStr) {
    struct in_addr ip, mask, network, broadcast;
    unsigned long hostCount;
   
    // Convert strings to network byte order
    if(inet_pton(AF_INET, ipStr, &ip) != 1) {
        fprintf(stderr, "Invalid IP Address\n");
        exit(EXIT_FAILURE);
    }

    if(inet_pton(AF_INET, maskStr, &mask) != 1) {
        fprintf(stderr, "Invalid Subnet Mask\n");
        exit(EXIT_FAILURE);
    }
    
    // Calculate network address
    network.s_addr = ip.s_addr & mask.s_addr;
    
    // Calculate broadcast address
    broadcast.s_addr = network.s_addr | ~mask.s_addr;

    // Calculate total number of hosts in the subnet
    hostCount = ntohl(~mask.s_addr) - 1; // subtract 1 for network address
    
    // Print results
    char networkStr[MAX_IP_LENGTH];
    char broadcastStr[MAX_IP_LENGTH];

    inet_ntop(AF_INET, &network, networkStr, sizeof(networkStr));
    inet_ntop(AF_INET, &broadcast, broadcastStr, sizeof(broadcastStr));
    
    printf("IP Address Given: %s\n", ipStr);
    printf("Subnet Mask Given: %s\n", maskStr);
    printf("Network Address: %s\n", networkStr);
    printf("Broadcast Address: %s\n", broadcastStr);
    printf("Total Hosts Available: %lu\n", hostCount);
}

int main() {
    char ip[MAX_IP_LENGTH], mask[MAX_MASK_LENGTH];

    printf("Welcome to the Subnet Calculator!\n");
    
    while(1) {
        printf("Enter IP Address (xxx.xxx.xxx.xxx) or type 'exit' to quit: ");
        fgets(ip, sizeof(ip), stdin);
        ip[strcspn(ip, "\n")] = 0; // Remove newline character
        
        if (strcmp(ip, "exit") == 0)
            break;

        printf("Enter Subnet Mask (xxx.xxx.xxx.xxx): ");
        fgets(mask, sizeof(mask), stdin);
        mask[strcspn(mask, "\n")] = 0;
        
        calculateSubnet(ip, mask);
        printf("\n");
    }
    
    printf("Thank you for using the Subnet Calculator. Goodbye!\n");
    return 0;
}