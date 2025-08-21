//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 100 // Maximum number of subnets
#define MAX_SUBNET_SIZE 30 // Maximum size of a subnet

typedef struct {
    char name[MAX_SUBNET_SIZE]; // Name of the subnet
    int size; // Size of the subnet
    int numHosts; // Number of hosts in the subnet
    int firstIP; // First IP address in the subnet
    int lastIP; // Last IP address in the subnet
} Subnet;

void printSubnet(Subnet subnet) {
    printf("Subnet name: %s\n", subnet.name);
    printf("Subnet size: %d\n", subnet.size);
    printf("Number of hosts: %d\n", subnet.numHosts);
    printf("First IP address: %d.%d.%d.%d\n", 
           (subnet.firstIP >> 24) & 0xFF, (subnet.firstIP >> 16) & 0xFF,
           (subnet.firstIP >> 8) & 0xFF, subnet.firstIP & 0xFF);
    printf("Last IP address: %d.%d.%d.%d\n", 
           (subnet.lastIP >> 24) & 0xFF, (subnet.lastIP >> 16) & 0xFF,
           (subnet.lastIP >> 8) & 0xFF, subnet.lastIP & 0xFF);
}

int main() {
    int numSubnets, i;
    Subnet subnets[MAX_SUBNETS];
    
    printf("Enter the number of subnets: ");
    scanf("%d", &numSubnets);
    
    for (i = 0; i < numSubnets; i++) {
        printf("Enter the name of subnet %d: ", i+1);
        scanf("%s", subnets[i].name);
        
        printf("Enter the size of subnet %d: ", i+1);
        scanf("%d", &subnets[i].size);
        
        subnets[i].numHosts = (int)pow(2, subnets[i].size) - 2; // Number of hosts = 2^size - 2 (one for network address and one for broadcast address)
        
        subnets[i].firstIP = (i * 256) + 1; // First IP address = (subnet number * 256) + 1
        subnets[i].lastIP = subnets[i].firstIP + subnets[i].numHosts - 1; // Last IP address = first IP address + number of hosts - 1
    }
    
    printf("Subnet list:\n");
    for (i = 0; i < numSubnets; i++) {
        printSubnet(subnets[i]);
    }
    
    return 0;
}