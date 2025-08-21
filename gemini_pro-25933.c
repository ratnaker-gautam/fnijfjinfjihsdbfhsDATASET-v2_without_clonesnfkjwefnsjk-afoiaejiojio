//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned int address;
    unsigned int mask;
    unsigned int network;
    unsigned int broadcast;
    unsigned int hostMin;
    unsigned int hostMax;
    unsigned int numHosts;
} Subnet;

int main() {
    Subnet subnet;
    char input[100];
    int prefixLen;

    printf("Enter an IP address and subnet mask (/prefix-length): ");
    fgets(input, sizeof(input), stdin);

    // Parse the input
    if (sscanf(input, "%u.%u.%u.%u/%d", &subnet.address, &subnet.mask, &subnet.mask, &subnet.mask, &prefixLen) != 5) {
        printf("Invalid input. Please enter an IP address and subnet mask in the format \"xxx.xxx.xxx.xxx/prefix-length\".\n");
        return 1;
    }

    // Convert the prefix length to a bitmask
    subnet.mask = 0xFFFFFFFF << (32 - prefixLen);

    // Calculate the network address
    subnet.network = subnet.address & subnet.mask;

    // Calculate the broadcast address
    subnet.broadcast = subnet.network | ~subnet.mask;

    // Calculate the minimum and maximum host addresses
    subnet.hostMin = subnet.network + 1;
    subnet.hostMax = subnet.broadcast - 1;

    // Calculate the number of hosts
    subnet.numHosts = pow(2, 32 - prefixLen) - 2;

    // Print the subnet information
    printf("Subnet Information:\n");
    printf("IP Address: %u.%u.%u.%u\n", subnet.address >> 24, (subnet.address >> 16) & 0xFF, (subnet.address >> 8) & 0xFF, subnet.address & 0xFF);
    printf("Subnet Mask: %u.%u.%u.%u\n", subnet.mask >> 24, (subnet.mask >> 16) & 0xFF, (subnet.mask >> 8) & 0xFF, subnet.mask & 0xFF);
    printf("Network Address: %u.%u.%u.%u\n", subnet.network >> 24, (subnet.network >> 16) & 0xFF, (subnet.network >> 8) & 0xFF, subnet.network & 0xFF);
    printf("Broadcast Address: %u.%u.%u.%u\n", subnet.broadcast >> 24, (subnet.broadcast >> 16) & 0xFF, (subnet.broadcast >> 8) & 0xFF, subnet.broadcast & 0xFF);
    printf("Minimum Host Address: %u.%u.%u.%u\n", subnet.hostMin >> 24, (subnet.hostMin >> 16) & 0xFF, (subnet.hostMin >> 8) & 0xFF, subnet.hostMin & 0xFF);
    printf("Maximum Host Address: %u.%u.%u.%u\n", subnet.hostMax >> 24, (subnet.hostMax >> 16) & 0xFF, (subnet.hostMax >> 8) & 0xFF, subnet.hostMax & 0xFF);
    printf("Number of Hosts: %u\n", subnet.numHosts);

    return 0;
}