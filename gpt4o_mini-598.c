//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IP_LENGTH 16
#define MASK_LENGTH 4

void parseIP(const char *ip, unsigned char *ipArray) {
    sscanf(ip, "%hhu.%hhu.%hhu.%hhu", &ipArray[0], &ipArray[1], &ipArray[2], &ipArray[3]);
}

void parseMask(const char *mask, unsigned char *maskArray) {
    sscanf(mask, "%hhu.%hhu.%hhu.%hhu", &maskArray[0], &maskArray[1], &maskArray[2], &maskArray[3]);
}

void calculateSubnet(const unsigned char *ipArray, const unsigned char *maskArray, unsigned char *networkArray, unsigned char *broadcastArray) {
    for (int i = 0; i < 4; i++) {
        networkArray[i] = ipArray[i] & maskArray[i];
        broadcastArray[i] = networkArray[i] | (~maskArray[i] & 0xFF);
    }
}

void displaySubnetDetails(const unsigned char *ipArray, const unsigned char *maskArray) {
    unsigned char networkArray[4], broadcastArray[4];
    
    calculateSubnet(ipArray, maskArray, networkArray, broadcastArray);
    
    printf("\nSubnet Details:\n");
    printf("IP Address:       %d.%d.%d.%d\n", ipArray[0], ipArray[1], ipArray[2], ipArray[3]);
    printf("Subnet Mask:      %d.%d.%d.%d\n", maskArray[0], maskArray[1], maskArray[2], maskArray[3]);
    printf("Network Address:  %d.%d.%d.%d\n", networkArray[0], networkArray[1], networkArray[2], networkArray[3]);
    printf("Broadcast Address: %d.%d.%d.%d\n", broadcastArray[0], broadcastArray[1], broadcastArray[2], broadcastArray[3]);
    
    unsigned int numHosts = (1 << (32 - (maskArray[0] + maskArray[1] + maskArray[2] + maskArray[3]))) - 2;
    printf("Number of Hosts:   %d\n", numHosts);
    
    printf("Valid Host Range:  %d.%d.%d.%d - %d.%d.%d.%d\n",
            networkArray[0], networkArray[1], networkArray[2], networkArray[3] + 1,
            broadcastArray[0], broadcastArray[1], broadcastArray[2], broadcastArray[3] - 1);
}

int validateIP(const char *ip) {
    int num, dots = 0;
    char *ptr;
    
    // Check if the total number of dots is 3
    ptr = strtok((char *)ip, ".");
    while (ptr) {
        if (!isdigit(*ptr)) return 0;
        num = atoi(ptr);
        if (num < 0 || num > 255) return 0;
        ptr = strtok(NULL, ".");
        dots++;
    }
    return dots == 4;
}

int validateMask(const char *mask) {
    unsigned char maskArray[4];
    parseMask(mask, maskArray);
    
    unsigned int maskValue = (maskArray[0] << 24) | (maskArray[1] << 16) | (maskArray[2] << 8) | maskArray[3];
    unsigned int invertedMaskValue = ~maskValue;
    
    // Check if the mask is a contiguous series of ones followed by zeros
    return (maskValue == 0 || (maskValue & (maskValue + 1)) == 0);
}

int main() {
    char ip[IP_LENGTH], mask[IP_LENGTH];
    unsigned char ipArray[4], maskArray[4];

    printf("Welcome to the C Subnet Calculator!\n");
    printf("Please enter an IP address (e.g., 192.168.1.1): ");
    fgets(ip, IP_LENGTH, stdin);
    ip[strcspn(ip, "\n")] = 0; // Remove the newline character

    if (!validateIP(ip)) {
        printf("Invalid IP address format!\n");
        return 1;
    }

    printf("Please enter a Subnet Mask (e.g., 255.255.255.0): ");
    fgets(mask, IP_LENGTH, stdin);
    mask[strcspn(mask, "\n")] = 0; // Remove the newline character

    if (!validateMask(mask)) {
        printf("Invalid subnet mask format!\n");
        return 1;
    }

    parseIP(ip, ipArray);
    parseMask(mask, maskArray);

    displaySubnetDetails(ipArray, maskArray);
    
    return 0;
}