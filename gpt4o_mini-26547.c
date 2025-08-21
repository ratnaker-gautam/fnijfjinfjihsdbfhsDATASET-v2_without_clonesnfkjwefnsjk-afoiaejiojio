//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_BUFFER 256

// Function Declarations
void calculateSubnet(const char* ip, const char* subnetMask);
void convertIPToBinary(const char* ip, char* binary);
void printSubnetDetails(const char* ip, const char* subnetMask, const char* network, const char* broadcast, int totalHosts);
int calculateTotalHosts(int subnetBits);

int main() {
    char ip[MAX_BUFFER];
    char subnetMask[MAX_BUFFER];

    printf("Welcome to the C Subnet Calculator!\n");
    printf("Enter an IP address (e.g., 192.168.1.1): ");
    fgets(ip, MAX_BUFFER, stdin);
    ip[strcspn(ip, "\n")] = 0; // Remove newline character

    printf("Enter Subnet Mask (e.g., 255.255.255.0): ");
    fgets(subnetMask, MAX_BUFFER, stdin);
    subnetMask[strcspn(subnetMask, "\n")] = 0; // Remove newline character

    calculateSubnet(ip, subnetMask);

    return 0;
}

void calculateSubnet(const char* ip, const char* subnetMask) {
    char binaryIP[35] = {0};
    char binarySubnet[35] = {0};
    char network[16] = {0};
    char broadcast[16] = {0};
    int totalHosts;
    
    // Convert IP and subnet mask to binary
    convertIPToBinary(ip, binaryIP);
    convertIPToBinary(subnetMask, binarySubnet);
    
    // Calculate Network Address
    for (int i = 0; i < 32; i++) {
        network[i/8] <<= 1;
        network[i/8] |= (binaryIP[i] - '0') & (binarySubnet[i] - '0');
    }
    
    // Calculate Broadcast Address
    for (int i = 0; i < 32; i++) {
        broadcast[i/8] <<= 1;
        broadcast[i/8] |= (binaryIP[i] - '0') | (~(binarySubnet[i] - '0') & 1);
    }

    // Count total hosts in the subnet
    totalHosts = calculateTotalHosts(32 - (__builtin_popcount(*((unsigned long*)subnetMask))));

    // Print results
    printSubnetDetails(ip, subnetMask, network, broadcast, totalHosts);
}

void convertIPToBinary(const char* ip, char* binary) {
    unsigned int octet;
    char* token;
    int index = 0;

    token = strtok((char*)ip, ".");
    while(token != NULL && index < 4) {
        octet = atoi(token);
        for(int i=7; i >= 0; i--) {
            binary[index * 8 + i] = (octet % 2) + '0';
            octet /= 2;
        }
        token = strtok(NULL, ".");
        index++;
    }
}

void printSubnetDetails(const char* ip, const char* subnetMask, const char* network, const char* broadcast, int totalHosts) {
    printf("\n=== Subnet Details ===\n");
    printf("IP Address: %s\n", ip);
    printf("Subnet Mask: %s\n", subnetMask);
    printf("Network Address: ");
    for(int i = 0; i < 4; i++) {
        printf("%d", network[i]);
        if(i < 3) printf(".");
    }
    printf("\n");

    printf("Broadcast Address: ");
    for(int i = 0; i < 4; i++) {
        printf("%d", broadcast[i]);
        if(i < 3) printf(".");
    }
    printf("\n");

    printf("Total Hosts: %d\n", totalHosts);
}

int calculateTotalHosts(int subnetBits) {
    return (int)(pow(2, subnetBits) - 2); // Subtracting 2 for Network and Broadcast addresses
}