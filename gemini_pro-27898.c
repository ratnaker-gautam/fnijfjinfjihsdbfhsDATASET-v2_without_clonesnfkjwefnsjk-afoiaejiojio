//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate the subnet mask
unsigned int calculateSubnetMask(unsigned int prefixLength) {
    unsigned int subnetMask = 0xFFFFFFFF;
    subnetMask = subnetMask << (32 - prefixLength);
    return subnetMask;
}

// Function to calculate the network address
unsigned int calculateNetworkAddress(unsigned int ipAddress, unsigned int subnetMask) {
    return ipAddress & subnetMask;
}

// Function to calculate the broadcast address
unsigned int calculateBroadcastAddress(unsigned int networkAddress, unsigned int subnetMask) {
    unsigned int broadcastAddress = networkAddress | (~subnetMask);
    return broadcastAddress;
}

// Function to calculate the number of hosts per subnet
unsigned int calculateNumberOfHostsPerSubnet(unsigned int prefixLength) {
    return pow(2, (32 - prefixLength)) - 2;
}

// Function to calculate the number of subnets
unsigned int calculateNumberOfSubnets(unsigned int prefixLength) {
    return pow(2, (prefixLength));
}

// Function to print the subnet information
void printSubnetInformation(unsigned int ipAddress, unsigned int prefixLength, unsigned int subnetMask, unsigned int networkAddress, unsigned int broadcastAddress, unsigned int numberOfHostsPerSubnet, unsigned int numberOfSubnets) {
    printf("IP Address: %u.%u.%u.%u\n", (ipAddress >> 24) & 0xFF, (ipAddress >> 16) & 0xFF, (ipAddress >> 8) & 0xFF, ipAddress & 0xFF);
    printf("Prefix Length: %u\n", prefixLength);
    printf("Subnet Mask: %u.%u.%u.%u\n", (subnetMask >> 24) & 0xFF, (subnetMask >> 16) & 0xFF, (subnetMask >> 8) & 0xFF, subnetMask & 0xFF);
    printf("Network Address: %u.%u.%u.%u\n", (networkAddress >> 24) & 0xFF, (networkAddress >> 16) & 0xFF, (networkAddress >> 8) & 0xFF, networkAddress & 0xFF);
    printf("Broadcast Address: %u.%u.%u.%u\n", (broadcastAddress >> 24) & 0xFF, (broadcastAddress >> 16) & 0xFF, (broadcastAddress >> 8) & 0xFF, broadcastAddress & 0xFF);
    printf("Number of Hosts per Subnet: %u\n", numberOfHostsPerSubnet);
    printf("Number of Subnets: %u\n", numberOfSubnets);
}

int main() {
    // Get the IP address from the user
    unsigned int ipAddress;
    printf("Enter the IP address: ");
    scanf("%u", &ipAddress);

    // Get the prefix length from the user
    unsigned int prefixLength;
    printf("Enter the prefix length: ");
    scanf("%u", &prefixLength);

    // Calculate the subnet mask, network address, broadcast address, number of hosts per subnet, and number of subnets
    unsigned int subnetMask = calculateSubnetMask(prefixLength);
    unsigned int networkAddress = calculateNetworkAddress(ipAddress, subnetMask);
    unsigned int broadcastAddress = calculateBroadcastAddress(networkAddress, subnetMask);
    unsigned int numberOfHostsPerSubnet = calculateNumberOfHostsPerSubnet(prefixLength);
    unsigned int numberOfSubnets = calculateNumberOfSubnets(prefixLength);

    // Print the subnet information
    printSubnetInformation(ipAddress, prefixLength, subnetMask, networkAddress, broadcastAddress, numberOfHostsPerSubnet, numberOfSubnets);

    return 0;
}