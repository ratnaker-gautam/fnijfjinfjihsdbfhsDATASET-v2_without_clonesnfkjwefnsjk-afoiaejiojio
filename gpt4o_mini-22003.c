//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_IP_LENGTH 16
#define MAX_SUBNET_LENGTH 16
#define MAX_INPUT_LENGTH 40

void calculateSubnet(char *ipAddress, char *subnetMask);
void splitIp(const char *ip, unsigned char *octets);
void printUsage(int network[4], int broadcast[4], int usableStart[4], int usableEnd[4]);

int main() {
    char ipAddress[MAX_IP_LENGTH];
    char subnetMask[MAX_SUBNET_LENGTH];

    printf("Welcome to the C Subnet Calculator!\n");
    printf("Enter the IP address (format xxx.xxx.xxx.xxx): ");
    fgets(ipAddress, sizeof(ipAddress), stdin);
    ipAddress[strcspn(ipAddress, "\n")] = 0;  // Remove newline character

    printf("Enter the Subnet Mask (format xxx.xxx.xxx.xxx): ");
    fgets(subnetMask, sizeof(subnetMask), stdin);
    subnetMask[strcspn(subnetMask, "\n")] = 0;  // Remove newline character

    calculateSubnet(ipAddress, subnetMask);

    return 0;
}

void calculateSubnet(char *ipAddress, char *subnetMask) {
    unsigned char ip[4], mask[4], network[4], broadcast[4], usableStart[4], usableEnd[4];
    unsigned int numberOfHosts;

    splitIp(ipAddress, ip);
    splitIp(subnetMask, mask);

    // Calculate Network Address
    for (int i = 0; i < 4; i++) {
        network[i] = ip[i] & mask[i];
    }

    // Calculate Broadcast Address
    for (int i = 0; i < 4; i++) {
        broadcast[i] = network[i] | (~mask[i] & 0xFF);
    }

    // Calculate Number of Hosts
    numberOfHosts = 1;
    for (int i = 0; i < 4; i++) {
        numberOfHosts *= (1 << (8 - __builtin_popcount(mask[i])));
    }
    numberOfHosts -= 2; // Exclude network and broadcast addresses

    // Calculate Usable Host Range
    for (int i = 0; i < 4; i++) {
        if (i == 3) {
            usableStart[i] = network[i] + 1; // First usable address
            usableEnd[i] = broadcast[i] - 1;  // Last usable address
        } else {
            usableStart[i] = network[i];
            usableEnd[i] = broadcast[i];
        }
    }

    printf("\nSubnet Calculation Result:\n");
    printUsage(network, broadcast, usableStart, usableEnd);
    printf("Total Usable Hosts: %u\n", numberOfHosts);
}

void splitIp(const char *ip, unsigned char *octets) {
    char *token;
    char ipCopy[MAX_INPUT_LENGTH];
    strcpy(ipCopy, ip); // Create a copy as strtok modifies the string
    token = strtok(ipCopy, ".");

    for (int i = 0; i < 4 && token != NULL; i++) {
        octets[i] = atoi(token);
        token = strtok(NULL, ".");
    }
}

void printUsage(int network[4], int broadcast[4], int usableStart[4], int usableEnd[4]) {
    printf("Network Address: %d.%d.%d.%d\n", network[0], network[1], network[2], network[3]);
    printf("Broadcast Address: %d.%d.%d.%d\n", broadcast[0], broadcast[1], broadcast[2], broadcast[3]);
    printf("Usable IP Address Range: %d.%d.%d.%d - %d.%d.%d.%d\n",
           usableStart[0], usableStart[1], usableStart[2], usableStart[3],
           usableEnd[0], usableEnd[1], usableEnd[2], usableEnd[3]);
}