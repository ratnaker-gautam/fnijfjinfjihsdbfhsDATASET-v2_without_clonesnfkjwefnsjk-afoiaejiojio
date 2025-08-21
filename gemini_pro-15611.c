//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate the network address
unsigned long long int calculateNetworkAddress(unsigned long long int ipAddress, unsigned int subnetMask) {
    return ipAddress & subnetMask;
}

// Function to calculate the broadcast address
unsigned long long int calculateBroadcastAddress(unsigned long long int ipAddress, unsigned int subnetMask) {
    return ipAddress | ~subnetMask;
}

// Function to calculate the number of hosts per subnet
unsigned long long int calculateNumberOfHostsPerSubnet(unsigned int subnetMask) {
    return pow(2, 32 - subnetMask) - 2;
}

// Function to print the subnet information
void printSubnetInformation(unsigned long long int ipAddress, unsigned int subnetMask) {
    unsigned long long int networkAddress = calculateNetworkAddress(ipAddress, subnetMask);
    unsigned long long int broadcastAddress = calculateBroadcastAddress(ipAddress, subnetMask);
    unsigned long long int numberOfHostsPerSubnet = calculateNumberOfHostsPerSubnet(subnetMask);

    printf("Subnet Information:\n");
    printf("IP Address: %llu.%llu.%llu.%llu\n", (ipAddress >> 24) & 0xFF, (ipAddress >> 16) & 0xFF, (ipAddress >> 8) & 0xFF, ipAddress & 0xFF);
    printf("Subnet Mask: %u\n", subnetMask);
    printf("Network Address: %llu.%llu.%llu.%llu\n", (networkAddress >> 24) & 0xFF, (networkAddress >> 16) & 0xFF, (networkAddress >> 8) & 0xFF, networkAddress & 0xFF);
    printf("Broadcast Address: %llu.%llu.%llu.%llu\n", (broadcastAddress >> 24) & 0xFF, (broadcastAddress >> 16) & 0xFF, (broadcastAddress >> 8) & 0xFF, broadcastAddress & 0xFF);
    printf("Number of Hosts per Subnet: %llu\n", numberOfHostsPerSubnet);
}

int main() {
    // Get the IP address from the user
    unsigned long long int ipAddress;
    printf("Enter the IP address: ");
    scanf("%llu", &ipAddress);

    // Get the subnet mask from the user
    unsigned int subnetMask;
    printf("Enter the subnet mask: ");
    scanf("%u", &subnetMask);

    // Print the subnet information
    printSubnetInformation(ipAddress, subnetMask);

    return 0;
}