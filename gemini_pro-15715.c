//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of bits in an IPv4 address
#define MAX_BITS 32

// Define the structure of an IPv4 address
typedef struct {
    unsigned char octets[4];
} IPv4Address;

// Define the structure of a subnet mask
typedef struct {
    unsigned char octets[4];
} SubnetMask;

// Define the function to calculate the network address
IPv4Address calculateNetworkAddress(IPv4Address ipAddress, SubnetMask subnetMask) {
    IPv4Address networkAddress;

    for (int i = 0; i < 4; i++) {
        networkAddress.octets[i] = ipAddress.octets[i] & subnetMask.octets[i];
    }

    return networkAddress;
}

// Define the function to calculate the broadcast address
IPv4Address calculateBroadcastAddress(IPv4Address ipAddress, SubnetMask subnetMask) {
    IPv4Address broadcastAddress;

    for (int i = 0; i < 4; i++) {
        broadcastAddress.octets[i] = ipAddress.octets[i] | ~subnetMask.octets[i];
    }

    return broadcastAddress;
}

// Define the function to calculate the number of hosts
unsigned int calculateNumberOfHosts(SubnetMask subnetMask) {
    unsigned int numberOfHosts = 0;

    for (int i = 0; i < 4; i++) {
        numberOfHosts += (unsigned int)pow(2, 8 - subnetMask.octets[i]);
    }

    return numberOfHosts - 2;
}

// Define the function to print the results
void printResults(IPv4Address ipAddress, SubnetMask subnetMask, IPv4Address networkAddress, IPv4Address broadcastAddress, unsigned int numberOfHosts) {
    printf("IP Address: %d.%d.%d.%d\n", ipAddress.octets[0], ipAddress.octets[1], ipAddress.octets[2], ipAddress.octets[3]);
    printf("Subnet Mask: %d.%d.%d.%d\n", subnetMask.octets[0], subnetMask.octets[1], subnetMask.octets[2], subnetMask.octets[3]);
    printf("Network Address: %d.%d.%d.%d\n", networkAddress.octets[0], networkAddress.octets[1], networkAddress.octets[2], networkAddress.octets[3]);
    printf("Broadcast Address: %d.%d.%d.%d\n", broadcastAddress.octets[0], broadcastAddress.octets[1], broadcastAddress.octets[2], broadcastAddress.octets[3]);
    printf("Number of Hosts: %d\n", numberOfHosts);
}

// Define the main function
int main() {
    // Define the IPv4 address
    IPv4Address ipAddress = {192, 168, 1, 10};

    // Define the subnet mask
    SubnetMask subnetMask = {255, 255, 255, 0};

    // Calculate the network address
    IPv4Address networkAddress = calculateNetworkAddress(ipAddress, subnetMask);

    // Calculate the broadcast address
    IPv4Address broadcastAddress = calculateBroadcastAddress(ipAddress, subnetMask);

    // Calculate the number of hosts
    unsigned int numberOfHosts = calculateNumberOfHosts(subnetMask);

    // Print the results
    printResults(ipAddress, subnetMask, networkAddress, broadcastAddress, numberOfHosts);

    return 0;
}