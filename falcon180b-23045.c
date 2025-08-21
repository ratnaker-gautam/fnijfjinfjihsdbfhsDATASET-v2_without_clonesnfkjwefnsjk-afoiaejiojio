//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAX_SUBNETS 1000

typedef struct {
    char ip[16];
    char netmask[16];
    int numHosts;
    int broadcast;
} Subnet;

int main() {
    int numSubnets, i;
    Subnet subnets[MAX_SUBNETS];

    // Get IP address and netmask from user
    char ip[16], netmask[16];
    printf("Enter IP address: ");
    scanf("%s", ip);
    printf("Enter netmask: ");
    scanf("%s", netmask);

    // Convert IP address and netmask to integer format
    int ipInt, netmaskInt;
    sscanf(ip, "%d.%d.%d.%d", &ipInt, &ipInt, &ipInt, &ipInt);
    sscanf(netmask, "%d.%d.%d.%d", &netmaskInt, &netmaskInt, &netmaskInt, &netmaskInt);

    // Calculate number of subnets
    numSubnets = (int) pow(2, (32 - netmaskInt));

    // Calculate number of hosts per subnet
    int numHostsPerSubnet = (int) pow(2, (32 - netmaskInt - 1));

    // Calculate broadcast address for each subnet
    for (i = 0; i < numSubnets; i++) {
        subnets[i].ip[0] = ipInt + (i * numHostsPerSubnet);
        subnets[i].ip[strlen(subnets[i].ip) - 1] = '\0';
        subnets[i].netmask[0] = netmaskInt;
        subnets[i].netmask[strlen(subnets[i].netmask) - 1] = '\0';
        subnets[i].numHosts = numHostsPerSubnet;
        subnets[i].broadcast = subnets[i].ip[0] + (numHostsPerSubnet - 1);
    }

    // Print subnet information
    printf("\nSubnet information:\n");
    printf("-------------------\n");
    printf("IP address: %s\n", ip);
    printf("Netmask: %s\n", netmask);
    printf("Number of subnets: %d\n", numSubnets);
    printf("Number of hosts per subnet: %d\n", numHostsPerSubnet);
    printf("Subnets:\n");
    for (i = 0; i < numSubnets; i++) {
        printf("Subnet %d: %s/%d (%d hosts)\n", i+1, subnets[i].ip, subnets[i].netmask, subnets[i].numHosts);
    }

    return 0;
}