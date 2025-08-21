//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void printBinary(unsigned char octet) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (octet >> i) & 1);
    }
}

void calculateSubnet(char *ipAddress, char *subnetMask) {
    struct in_addr ip, mask;
    if (inet_aton(ipAddress, &ip) == 0) {
        printf("Invalid IP address format.\n");
        exit(EXIT_FAILURE);
    }
    if (inet_aton(subnetMask, &mask) == 0) {
        printf("Invalid subnet mask format.\n");
        exit(EXIT_FAILURE);
    }

    // Calculate network address and broadcast address
    struct in_addr networkAddress, broadcastAddress, temp;
    networkAddress.s_addr = ip.s_addr & mask.s_addr;
    broadcastAddress.s_addr = networkAddress.s_addr | ~mask.s_addr;

    // Display results
    printf("----- Subnet Information -----\n");
    printf("IP Address: %s\n", ipAddress);
    printf("Subnet Mask: %s\n", subnetMask);

    printf("Network Address: %s\n", inet_ntoa(networkAddress));
    printf("Broadcast Address: %s\n", inet_ntoa(broadcastAddress));

    printf("Binary Representation:\n");
    printf("IP Address: ");
    printBinary(ip.s_addr >> 24);
    printf(".");
    printBinary((ip.s_addr >> 16) & 0xFF);
    printf(".");
    printBinary((ip.s_addr >> 8) & 0xFF);
    printf(".");
    printBinary(ip.s_addr & 0xFF);
    printf("\n");

    printf("Subnet Mask: ");
    printBinary(mask.s_addr >> 24);
    printf(".");
    printBinary((mask.s_addr >> 16) & 0xFF);
    printf(".");
    printBinary((mask.s_addr >> 8) & 0xFF);
    printf(".");
    printBinary(mask.s_addr & 0xFF);
    printf("\n");

    // Calculate number of hosts
    unsigned long numberOfHosts = (unsigned long) (pow(2, (32 - __builtin_popcount(mask.s_addr))) - 2);
    printf("Total number of usable hosts: %lu\n", numberOfHosts);

    printf("------------------------------\n");
}

int main() {
    char ipAddress[16];
    char subnetMask[16];

    printf("Welcome to the Brave Subnet Calculator!\n");
    printf("Please enter a valid IP address: ");
    fgets(ipAddress, sizeof(ipAddress), stdin);
    ipAddress[strcspn(ipAddress, "\n")] = 0; // Remove newline

    printf("Please enter a valid Subnet Mask: ");
    fgets(subnetMask, sizeof(subnetMask), stdin);
    subnetMask[strcspn(subnetMask, "\n")] = 0; // Remove newline

    calculateSubnet(ipAddress, subnetMask);

    return 0;
}