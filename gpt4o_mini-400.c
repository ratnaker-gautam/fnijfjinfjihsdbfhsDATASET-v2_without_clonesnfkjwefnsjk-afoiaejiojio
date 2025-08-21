//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_IP_LEN 16
#define MAX_MASK_LEN 3
#define MAX_HOSTS 256

// Function prototypes
void calculateSubnet(char *ipAddress, char *subnetMask);
void convertToBinary(unsigned int num, char *binary);
void printResults(unsigned int network, unsigned int broadcast, unsigned int usableHosts);

int main() {
    char ipAddress[MAX_IP_LEN];
    char subnetMask[MAX_MASK_LEN];

    printf("Welcome to the Subnet Calculator!\n");
    printf("Please enter the IP address (format: x.x.x.x): ");
    fgets(ipAddress, MAX_IP_LEN, stdin);
    ipAddress[strcspn(ipAddress, "\n")] = 0; // Remove newline character

    printf("Please enter the subnet mask (format: x.x.x.x): ");
    fgets(subnetMask, MAX_MASK_LEN, stdin);
    subnetMask[strcspn(subnetMask, "\n")] = 0; // Remove newline character

    calculateSubnet(ipAddress, subnetMask);

    return 0;
}

void calculateSubnet(char *ipAddress, char *subnetMask) {
    struct in_addr ip, mask;
    if (inet_pton(AF_INET, ipAddress, &ip) <= 0) {
        fprintf(stderr, "Invalid IP address format.\n");
        exit(EXIT_FAILURE);
    }
    if (inet_pton(AF_INET, subnetMask, &mask) <= 0) {
        fprintf(stderr, "Invalid subnet mask format.\n");
        exit(EXIT_FAILURE);
    }

    unsigned int ipDecimal = ntohl(ip.s_addr);
    unsigned int maskDecimal = ntohl(mask.s_addr);
    unsigned int network = ipDecimal & maskDecimal;
    unsigned int broadcast = network | ~maskDecimal;
    
    unsigned int usableHosts = (broadcast - network - 1);
    if (usableHosts < 0) {
        usableHosts = 0; // No usable hosts available
    }
    
    printResults(network, broadcast, usableHosts);
}

void convertToBinary(unsigned int num, char *binary) {
    binary[32] = '\0'; // Null-terminate the string
    for (int i = 31; i >= 0; i--) {
        binary[i] = (num % 2) + '0'; // Convert to character '0' or '1'
        num /= 2;
    }
}

void printResults(unsigned int network, unsigned int broadcast, unsigned int usableHosts) {
    char networkBinary[33], broadcastBinary[33];
    convertToBinary(network, networkBinary);
    convertToBinary(broadcast, broadcastBinary);

    printf("Results:\n");
    printf("Network Address: %u.%u.%u.%u\n",
           (network >> 24) & 0xFF,
           (network >> 16) & 0xFF,
           (network >> 8) & 0xFF,
           network & 0xFF);
    printf("Broadcast Address: %u.%u.%u.%u\n",
           (broadcast >> 24) & 0xFF,
           (broadcast >> 16) & 0xFF,
           (broadcast >> 8) & 0xFF,
           broadcast & 0xFF);
    printf("Usable Host Range: %u.%u.%u.%u - %u.%u.%u.%u\n",
           ((network >> 24) & 0xFF),
           ((network >> 16) & 0xFF),
           ((network >> 8) & 0xFF),
           (network & 0xFF) + 1,
           ((broadcast >> 24) & 0xFF),
           ((broadcast >> 16) & 0xFF),
           ((broadcast >> 8) & 0xFF),
           (broadcast & 0xFF) - 1);
    printf("Total Usable Hosts: %u\n", usableHosts);
}