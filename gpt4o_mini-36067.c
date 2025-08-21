//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SUBNETS 16
#define MAX_NAME_LENGTH 16

typedef struct {
    int subnetMask;         // Subnet mask
    char subnetName[MAX_NAME_LENGTH]; // Name of the subnet
    unsigned long subnets[MAX_SUBNETS]; // Array to hold subnet addresses
    int subnetCount;        // Count of subnets
} SubnetInfo;

void printTitle() {
    printf("=======================================\n");
    printf("         C Subnet Calculator          \n");
    printf("=======================================\n");
}

void getIPv4Address(char *ipAddress) {
    printf("Please enter the IPv4 address (e.g., 192.168.1.1): ");
    fgets(ipAddress, 16, stdin);
    ipAddress[strcspn(ipAddress, "\n")] = 0; // Remove newline character
}

void getSubnetMask(int *subnetMask) {
    printf("Please enter the subnet mask (e.g., 24 for 255.255.255.0): ");
    scanf("%d", subnetMask);
}

unsigned long ipToLong(const char *ipAddress) {
    unsigned long longIP = 0;
    int octet;
    char *token;
    char ipCopy[16];

    strcpy(ipCopy, ipAddress);
    
    token = strtok(ipCopy, ".");
    while (token != NULL) {
        octet = atoi(token);
        longIP = (longIP << 8) | (octet & 0xFF); // Shift left to add new octet
        token = strtok(NULL, ".");
    }
    return longIP;
}

void longToIp(unsigned long longIP, char *ipAddress) {
    sprintf(ipAddress, "%lu.%lu.%lu.%lu", 
            (longIP >> 24) & 0xFF, 
            (longIP >> 16) & 0xFF, 
            (longIP >> 8) & 0xFF, 
            longIP & 0xFF);
}

void calculateSubnets(SubnetInfo *subnetInfo, unsigned long longIP, int subnetMask) {
    unsigned long baseIP = longIP & ((1UL << (32 - subnetMask)) - 1);
    int numberOfSubnets = pow(2, (subnetMask - 24));
    subnetInfo->subnetCount = numberOfSubnets;

    for (int i = 0; i < numberOfSubnets; i++) {
        subnetInfo->subnets[i] = baseIP + (i * (1UL << (32 - subnetMask)));
        snprintf(subnetInfo->subnetName[i], MAX_NAME_LENGTH, "Subnet-%d", i + 1);
    }
    subnetInfo->subnetMask = subnetMask;
}

void displaySubnets(SubnetInfo *subnetInfo) {
    char ipAddress[16];
    
    printf("\nYour calculated subnets are:\n");
    for (int i = 0; i < subnetInfo->subnetCount; i++) {
        longToIp(subnetInfo->subnets[i], ipAddress);
        printf("%s: %s\n", subnetInfo->subnetName[i], ipAddress);
    }
}

int main() {
    SubnetInfo subnetInfo;
    char ipAddress[16];
    int subnetMask;

    printTitle(); // Display the title
    getIPv4Address(ipAddress); // Get input IP address
    getSubnetMask(&subnetMask); // Get input subnet mask

    unsigned long longIP = ipToLong(ipAddress); // Convert IP address to long form
    calculateSubnets(&subnetInfo, longIP, subnetMask); // Calculate the subnets
    displaySubnets(&subnetInfo); // Display the calculated subnets

    printf("Thank you for using the C Subnet Calculator!\n");
    printf("May your networking endeavors be calm and fruitful.\n");

    return 0;
}