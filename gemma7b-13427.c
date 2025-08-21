//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 256

int main()
{
    int subnetMask, hostBits, networkBits, broadcastAddress, subnetAddress, hostAddress;
    char subnetMaskStr[MAX], hostBitsStr[MAX], networkBitsStr[MAX], broadcastAddressStr[MAX], subnetAddressStr[MAX], hostAddressStr[MAX];

    printf("Enter subnet mask in binary: ");
    scanf("%s", subnetMaskStr);

    subnetMask = convertSubNetMaskToInteger(subnetMaskStr);

    printf("Enter number of host bits: ");
    scanf("%s", hostBitsStr);

    hostBits = convertHostBitsToInteger(hostBitsStr);

    networkBits = calculateNetworkBits(subnetMask, hostBits);

    broadcastAddress = calculateBroadcastAddress(subnetMask, networkBits);

    subnetAddress = calculateSubnetAddress(subnetMask, networkBits);

    hostAddress = calculateHostAddress(subnetMask, networkBits, hostBits);

    printSubnetInformation(subnetMaskStr, hostBitsStr, networkBitsStr, broadcastAddressStr, subnetAddressStr, hostAddressStr);

    return 0;
}

int convertSubNetMaskToInteger(char *subnetMaskStr)
{
    int subnetMask = 0;
    int i = 0;

    while (subnetMaskStr[i] != '\0')
    {
        int bit = subnetMaskStr[i] - '0';
        subnetMask |= 1 << (3 - bit) * i;
        i++;
    }

    return subnetMask;
}

int convertHostBitsToInteger(char *hostBitsStr)
{
    int hostBits = 0;
    int i = 0;

    while (hostBitsStr[i] != '\0')
    {
        int bit = hostBitsStr[i] - '0';
        hostBits |= 1 << (3 - bit) * i;
        i++;
    }

    return hostBits;
}

int calculateNetworkBits(int subnetMask, int hostBits)
{
    int networkBits = 0;

    while (subnetMask & (1 << networkBits))
    {
        networkBits++;
    }

    return networkBits - hostBits;
}

int calculateBroadcastAddress(int subnetMask, int networkBits)
{
    int broadcastAddress = (subnetMask & ~((1 << networkBits) - 1)) | 0xFF;

    return broadcastAddress;
}

int calculateSubnetAddress(int subnetMask, int networkBits)
{
    int subnetAddress = (subnetMask & ~((1 << networkBits) - 1)) >> networkBits;

    return subnetAddress;
}

int calculateHostAddress(int subnetMask, int networkBits, int hostBits)
{
    int hostAddress = (subnetMask & ((1 << hostBits) - 1)) | hostBits;

    return hostAddress;
}

void printSubnetInformation(char *subnetMaskStr, char *hostBitsStr, char *networkBitsStr, char *broadcastAddressStr, char *subnetAddressStr, char *hostAddressStr)
{
    printf("Subnet Mask: %s\n", subnetMaskStr);
    printf("Number of Host Bits: %s\n", hostBitsStr);
    printf("Network Bits: %s\n", networkBitsStr);
    printf("Broadcast Address: %s\n", broadcastAddressStr);
    printf("Subnet Address: %s\n", subnetAddressStr);
    printf("Host Address: %s\n", hostAddressStr);
}