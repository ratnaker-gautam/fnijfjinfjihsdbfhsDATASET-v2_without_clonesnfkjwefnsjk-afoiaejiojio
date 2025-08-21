//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void calculateSubnet(char* ip, char* mask) {
    struct in_addr ipAddr, maskAddr, networkAddr, broadcastAddr;
    
    // Convert the IP address and subnet mask from string to binary form
    if (inet_pton(AF_INET, ip, &ipAddr) != 1) {
        printf("Invalid IP address format.\n");
        return;
    }
    
    if (inet_pton(AF_INET, mask, &maskAddr) != 1) {
        printf("Invalid subnet mask format.\n");
        return;
    }

    // Calculate the network address
    networkAddr.s_addr = ipAddr.s_addr & maskAddr.s_addr;

    // Calculate the broadcast address
    broadcastAddr.s_addr = networkAddr.s_addr | ~maskAddr.s_addr;

    // Display results
    printf("IP Address: %s\n", ip);
    printf("Subnet Mask: %s\n", mask);
    printf("Network Address: %s\n", inet_ntoa(networkAddr));
    printf("Broadcast Address: %s\n", inet_ntoa(broadcastAddr));

    // Calculate valid host range
    struct in_addr firstHost, lastHost;
    firstHost.s_addr = networkAddr.s_addr + 1;
    lastHost.s_addr = broadcastAddr.s_addr - 1;

    printf("Valid Host Range: %s - %s\n", inet_ntoa(firstHost), inet_ntoa(lastHost));
}

void getInput(char* ip, char* mask) {
    printf("Enter an IP Address (e.g., 192.168.1.1): ");
    fgets(ip, 16, stdin);
    ip[strcspn(ip, "\n")] = 0; // Remove trailing newline

    printf("Enter Subnet Mask (e.g., 255.255.255.0): ");
    fgets(mask, 16, stdin);
    mask[strcspn(mask, "\n")] = 0; // Remove trailing newline
}

int main() {
    char ip[16];
    char mask[16];
    
    // Welcome message
    printf("Welcome to the Subnet Calculator!\n");
    printf("-----------------------------------\n");
    
    // Get input from user
    getInput(ip, mask);
    
    // Calculate and display subnet information
    calculateSubnet(ip, mask);

    return 0;
}