//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

// Function to validate if a given string is a valid IP address
int isValidIPAddress(const char *ip) {
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ip, &(sa.sin_addr));
    return result != 0;
}

// Function to validate if a given subnet mask is valid
int isValidSubnetMask(const char *subnet) {
    unsigned int mask;
    return inet_pton(AF_INET, subnet, (struct in_addr *)&mask) && (mask == (mask & -mask)); // Check if it's contiguous
}

// Function to calculate the number of hosts in the subnet
int calculateNumberOfHosts(int cidr) {
    return (1 << (32 - cidr)) - 2; // 2 for network and broadcast addresses
}

// Function to display the binary representation of an IP address
void displayBinaryIp(const char *ip) {
    unsigned int octets[4];
    sscanf(ip, "%u.%u.%u.%u", &octets[0], &octets[1], &octets[2], &octets[3]);
    for (int i = 0; i < 4; i++) {
        for (int j = 7; j >= 0; j--) {
            printf("%d", (octets[i] >> j) & 1);
        }
        if (i < 3) printf(".");
    }
    printf("\n");
}

// Function to convert CIDR to subnet mask string
void cidrToSubnetMask(int cidr, char *subnetMask) {
    unsigned int mask = (0xFFFFFFFF << (32 - cidr)) & 0xFFFFFFFF;
    snprintf(subnetMask, 16, "%u.%u.%u.%u",
             (mask >> 24) & 0xFF, (mask >> 16) & 0xFF,
             (mask >> 8) & 0xFF, mask & 0xFF);
}

int main() {
    char ip[16];
    char subnet[16];
    int cidr;

    printf("Welcome to the Subnet Calculator!\n");
    
    // Get the IP address from user
    do {
        printf("Enter a valid IPv4 address (e.g., 192.168.1.1): ");
        scanf("%15s", ip);
    } while (!isValidIPAddress(ip));

    // Get the subnet mask or CIDR from user
    do {
        printf("Enter a valid subnet mask or CIDR (e.g., 255.255.255.0 or 24): ");
        scanf("%15s", subnet);
        if (strchr(subnet, '.')) {
            if (!isValidSubnetMask(subnet)) {
                printf("Invalid subnet mask. Please try again.\n");
            }
        } else {
            cidr = atoi(subnet);
            if (cidr < 0 || cidr > 32) {
                printf("CIDR must be between 0 and 32. Please try again.\n");
            }
        }
    } while (1);

    // If subnet mask was given in CIDR form, convert subnet mask
    if (strchr(subnet, '.')) {
        cidr = 0;
        unsigned int mask;
        inet_pton(AF_INET, subnet, (struct in_addr *)&mask);
        while (mask) {
            mask >>= 1;
            cidr++;
        }
    }

    // Calculating subnet mask from CIDR
    char subnetMask[16];
    cidrToSubnetMask(cidr, subnetMask);
    
    // Calculate the number of usable hosts
    int numberOfHosts = calculateNumberOfHosts(cidr);

    printf("\n*** Subnet Information ***\n");
    printf("IP Address: %s\n", ip);
    printf("Subnet Mask: %s\n", subnetMask);
    printf("CIDR Notation: /%d\n", cidr);
    printf("Total Usable Hosts: %d\n", numberOfHosts);
    
    printf("\nBinary Representation of IP Address: ");
    displayBinaryIp(ip);
    
    printf("Thank you for using the Subnet Calculator!\n");
    
    return 0;
}