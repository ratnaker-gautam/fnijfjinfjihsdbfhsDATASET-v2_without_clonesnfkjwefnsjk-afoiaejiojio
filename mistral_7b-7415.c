//MISTRAL-7B DATASET v1.0 Category: Subnet Calculator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned int ip;
    unsigned int mask;
} Subnet;

void CalculateSubnetInfo(Subnet subnet) {
    unsigned int usableHosts, broadcastAddress;

    // Calculate usable hosts
    usableHosts = (~subnet.mask & subnet.ip) + 1;

    // Calculate broadcast address
    broadcastAddress = subnet.ip | subnet.mask;

    printf("\nSubnet Information for IP: %d.%d.%d.%d\n", (subnet.ip >> 8), (subnet.ip >> 16), (subnet.ip >> 24), subnet.ip & 0xFF);
    printf("Subnet Mask: %d.%d.%d.%d\n", (subnet.mask >> 8), (subnet.mask >> 16), (subnet.mask >> 24), subnet.mask & 0xFF);
    printf("Usable Hosts: %d\n", usableHosts);
    printf("Broadcast Address: %d.%d.%d.%d\n", (broadcastAddress >> 8), (broadcastAddress >> 16), (broadcastAddress >> 24), broadcastAddress & 0xFF);
}

void ConvertStringToIP(char str[16], Subnet* subnet) {
    int i;
    unsigned int octet;

    sscanf(str, "%d.%d.%d.%d", &octet, &octet, &octet, &octet);

    subnet->ip = octet;
    subnet->ip |= (octet << 8);
    subnet->ip |= (octet << 16);
    subnet->ip |= (octet << 24);
}

void ConvertIPToString(Subnet subnet, char str[16]) {
    int i;
    unsigned char byte1, byte2, byte3, byte4;

    byte1 = subnet.ip >> 24;
    byte2 = (subnet.ip >> 16) & 0xFF;
    byte3 = (subnet.ip >> 8) & 0xFF;
    byte4 = subnet.ip & 0xFF;

    sprintf(str, "%d.%d.%d.%d", byte1, byte2, byte3, byte4);
}

int main() {
    char ipStr[16], subnetMaskStr[10];
    Subnet subnet, subnetMask;

    printf("Welcome to NetWizard, the enchanted subnet calculator!\n");
    printf("Enter IP address: ");
    fgets(ipStr, sizeof(ipStr), stdin);
    ipStr[strcspn(ipStr, "\n")] = '\0';
    ConvertStringToIP(ipStr, &subnet);

    printf("Enter subnet mask: ");
    fgets(subnetMaskStr, sizeof(subnetMaskStr), stdin);
    subnetMaskStr[strcspn(subnetMaskStr, "\n")] = '\0';
    sscanf(subnetMaskStr, "%d.%d.%d.%d", &subnetMask.mask, &subnetMask.mask, &subnetMask.mask, &subnetMask.mask);

    CalculateSubnetInfo(subnet);
    CalculateSubnetInfo(subnetMask);

    printf("\nSubnet Info for Subnet Mask:\n");
    ConvertIPToString(subnetMask, ipStr);
    printf("IP Address: %s\n", ipStr);
    CalculateSubnetInfo(subnet);

    return 0;
}