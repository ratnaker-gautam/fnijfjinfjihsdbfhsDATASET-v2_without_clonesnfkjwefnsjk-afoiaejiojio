//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void printBinary(char *ipBinary, int length) {
    for (int j = 0; j < length; j++) {
        printf("%c", ipBinary[j]);
        if ((j + 1) % 8 == 0 && j != length - 1) {
            printf(".");
        }
    }
    printf("\n");
}

void calculateSubnet(char *ipStr, char *subnetMaskStr) {
    struct in_addr ipAddr, subnetMask;
    
    if (inet_pton(AF_INET, ipStr, &ipAddr) <= 0) {
        perror("Invalid IP Address");
        exit(EXIT_FAILURE);
    }

    if (inet_pton(AF_INET, subnetMaskStr, &subnetMask) <= 0) {
        perror("Invalid Subnet Mask");
        exit(EXIT_FAILURE);
    }
    
    unsigned int ip = ntohl(ipAddr.s_addr);
    unsigned int mask = ntohl(subnetMask.s_addr);
    
    unsigned int networkAddress = ip & mask;
    unsigned int broadcastAddress = networkAddress | ~mask;
    
    struct in_addr netAddr, broadAddr;
    netAddr.s_addr = htonl(networkAddress);
    broadAddr.s_addr = htonl(broadcastAddress);

    printf("Network Address: %s\n", inet_ntoa(netAddr));
    printf("Broadcast Address: %s\n", inet_ntoa(broadAddr));
    
    char ipBinary[32] = "";
    char subnetBinary[32] = "";

    for (int i = 0; i < 32; i++) {
        ipBinary[i] = (ip & (1 << (31 - i))) ? '1' : '0';
        subnetBinary[i] = (mask & (1 << (31 - i))) ? '1' : '0';
    }

    printf("IP in Binary: ");
    printBinary(ipBinary, 32);

    printf("Subnet Mask in Binary: ");
    printBinary(subnetBinary, 32);
}

void validateInput(char *inputStr) {
    char *token;
    int dots = 0;

    token = strtok(inputStr, ".");
    while (token != NULL) {
        dots++;
        int num = atoi(token);
        if (num < 0 || num > 255) {
            fprintf(stderr, "Each octet should be in the range 0-255.\n");
            exit(EXIT_FAILURE);
        }
        token = strtok(NULL, ".");
    }

    if (dots != 4) {
        fprintf(stderr, "Please provide a valid IP address format (xxx.xxx.xxx.xxx).\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    char ipStr[16];
    char subnetMaskStr[16];

    printf("Welcome to the C Subnet Calculator!\n");
    
    printf("Please enter the IP Address (format: xxx.xxx.xxx.xxx): ");
    fgets(ipStr, sizeof(ipStr), stdin);
    ipStr[strcspn(ipStr, "\n")] = 0;  // Remove newline character
    validateInput(ipStr);

    printf("Please enter the Subnet Mask (format: xxx.xxx.xxx.xxx): ");
    fgets(subnetMaskStr, sizeof(subnetMaskStr), stdin);
    subnetMaskStr[strcspn(subnetMaskStr, "\n")] = 0;  // Remove newline character
    validateInput(subnetMaskStr);

    calculateSubnet(ipStr, subnetMaskStr);

    printf("Thank you for using the C Subnet Calculator! Goodbye!\n");

    return 0;
}