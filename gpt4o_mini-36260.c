//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_IP_LENGTH 16
#define MAX_MASK_LENGTH 3

void calculateSubnet(const char *ipAddress, const char *subnetMask);
int isValidIpAddress(const char *ipAddress);
int isValidSubnetMask(const char *subnetMask);
void printSubnetDetails(uint32_t ip, uint32_t mask);

int main() {
    char ipAddress[MAX_IP_LENGTH];
    char subnetMask[MAX_MASK_LENGTH];

    printf("Subnet Calculator\n");
    printf("==================\n");

    // Get user input
    printf("Enter IP Address (x.x.x.x): ");
    fgets(ipAddress, MAX_IP_LENGTH, stdin);
    ipAddress[strcspn(ipAddress, "\n")] = 0; // Remove trailing newline

    printf("Enter Subnet Mask (0-32): ");
    fgets(subnetMask, MAX_MASK_LENGTH, stdin);
    subnetMask[strcspn(subnetMask, "\n")] = 0; // Remove trailing newline

    // Validate input
    if (!isValidIpAddress(ipAddress)) {
        fprintf(stderr, "Invalid IP Address format\n");
        return EXIT_FAILURE;
    }

    if (!isValidSubnetMask(subnetMask)) {
        fprintf(stderr, "Invalid Subnet Mask. Please provide a value between 0 and 32\n");
        return EXIT_FAILURE;
    }

    calculateSubnet(ipAddress, subnetMask);
    return EXIT_SUCCESS;
}

void calculateSubnet(const char *ipAddress, const char *subnetMask) {
    struct sockaddr_in sa;
    uint32_t ip, mask;

    // Convert input IP to binary
    inet_pton(AF_INET, ipAddress, &(sa.sin_addr));
    ip = ntohl(sa.sin_addr.s_addr);

    // Convert subnet mask to binary
    int maskLength = atoi(subnetMask);
    mask = (maskLength == 0) ? 0 : (~0U >> (32 - maskLength));

    printSubnetDetails(ip, mask);
}

void printSubnetDetails(uint32_t ip, uint32_t mask) {
    uint32_t networkAddress = ip & mask;
    uint32_t broadcastAddress = networkAddress | ~mask;

    printf("\nSubnet Calculation Results:\n");
    printf("----------------------------------\n");
    printf("IP Address: %d.%d.%d.%d\n", (ip >> 24) & 0xFF, (ip >> 16) & 0xFF, (ip >> 8) & 0xFF, ip & 0xFF);
    printf("Subnet Mask: %d.%d.%d.%d\n", (mask >> 24) & 0xFF, (mask >> 16) & 0xFF, (mask >> 8) & 0xFF, mask & 0xFF);
    printf("Network Address: %d.%d.%d.%d\n", (networkAddress >> 24) & 0xFF, (networkAddress >> 16) & 0xFF, (networkAddress >> 8) & 0xFF, networkAddress & 0xFF);
    printf("Broadcast Address: %d.%d.%d.%d\n", (broadcastAddress >> 24) & 0xFF, (broadcastAddress >> 16) & 0xFF, (broadcastAddress >> 8) & 0xFF, broadcastAddress & 0xFF);
    printf("----------------------------------\n");
}

int isValidIpAddress(const char *ipAddress) {
    struct sockaddr_in sa;
    return inet_pton(AF_INET, ipAddress, &(sa.sin_addr)) != 0;
}

int isValidSubnetMask(const char *subnetMask) {
    int mask = atoi(subnetMask);
    return (mask >= 0 && mask <= 32);
}