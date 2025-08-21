//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void calculateSubnet(const char *ip, const char *subnetMask) {
    struct in_addr ipAddr, maskAddr, netAddr, broadcastAddr;
    
    // Convert strings to in_addr
    inet_pton(AF_INET, ip, &ipAddr);
    inet_pton(AF_INET, subnetMask, &maskAddr);

    // Calculate Network Address
    netAddr.s_addr = ipAddr.s_addr & maskAddr.s_addr;

    // Calculate Broadcast Address
    broadcastAddr.s_addr = netAddr.s_addr | ~maskAddr.s_addr;

    // Print Results
    char netStr[INET_ADDRSTRLEN];
    char broadcastStr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &netAddr, netStr, sizeof(netStr));
    inet_ntop(AF_INET, &broadcastAddr, broadcastStr, sizeof(broadcastStr));

    printf("IP Address: %s\n", ip);
    printf("Subnet Mask: %s\n", subnetMask);
    printf("Network Address: %s\n", netStr);
    printf("Broadcast Address: %s\n", broadcastStr);
}

void printUsage() {
    printf("Usage: subnet_calculator <IP Address> <Subnet Mask>\n");
    printf("Example: subnet_calculator 192.168.1.10 255.255.255.0\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printUsage();
        return EXIT_FAILURE;
    }

    // Verify IP Address and Subnet Mask format
    struct in_addr tempAddr;
    if (inet_pton(AF_INET, argv[1], &tempAddr) <= 0) {
        printf("Invalid IP address format.\n");
        return EXIT_FAILURE;
    }
    if (inet_pton(AF_INET, argv[2], &tempAddr) <= 0) {
        printf("Invalid Subnet Mask format.\n");
        return EXIT_FAILURE;
    }

    // Call the subnet calculation function
    calculateSubnet(argv[1], argv[2]);

    return EXIT_SUCCESS;
}