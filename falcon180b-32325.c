//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 32
#define IP_ADDRESS_LENGTH 15

// Struct to hold subnet information
typedef struct {
    char ipAddress[IP_ADDRESS_LENGTH];
    char subnetMask[IP_ADDRESS_LENGTH];
    int numHosts;
} Subnet;

void printSubnet(Subnet subnet) {
    printf("IP Address: %s\n", subnet.ipAddress);
    printf("Subnet Mask: %s\n", subnet.subnetMask);
    printf("Number of Hosts: %d\n\n", subnet.numHosts);
}

void addSubnet(Subnet* subnets, int numSubnets, char ipAddress[IP_ADDRESS_LENGTH], char subnetMask[IP_ADDRESS_LENGTH], int numHosts) {
    if (numSubnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        exit(1);
    }

    strcpy(subnets[numSubnets].ipAddress, ipAddress);
    strcpy(subnets[numSubnets].subnetMask, subnetMask);
    subnets[numSubnets].numHosts = numHosts;

    numSubnets++;
}

int main() {
    int numSubnets = 0;
    Subnet subnets[MAX_SUBNETS];

    // Example subnet calculations
    addSubnet(subnets, numSubnets, "192.168.1.0", "255.255.255.0", 254);
    addSubnet(subnets, numSubnets, "10.0.0.0", "255.0.0.0", 16777214);
    addSubnet(subnets, numSubnets, "172.16.0.0", "255.240.0.0", 1048574);

    // Print all subnets
    printf("Subnets:\n");
    for (int i = 0; i < numSubnets; i++) {
        printSubnet(subnets[i]);
    }

    return 0;
}