//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants for network classes
#define CLASS_A 1
#define CLASS_B 2
#define CLASS_C 3
#define CLASS_D 4
#define CLASS_E 5

// Constants for subnet masks
#define SUBNET_MASK_CLASS_A "255.0.0.0"
#define SUBNET_MASK_CLASS_B "255.255.0.0"
#define SUBNET_MASK_CLASS_C "255.255.255.0"
#define SUBNET_MASK_CLASS_D "255.255.255.255"
#define SUBNET_MASK_CLASS_E "255.255.255.255.255"

// Function to get the network class
int getNetworkClass(unsigned long ipAddress) {
  unsigned long firstOctet = ipAddress >> 24;

  if (firstOctet >= 0 && firstOctet <= 127) {
    return CLASS_A;
  } else if (firstOctet >= 128 && firstOctet <= 191) {
    return CLASS_B;
  } else if (firstOctet >= 192 && firstOctet <= 223) {
    return CLASS_C;
  } else if (firstOctet >= 224 && firstOctet <= 239) {
    return CLASS_D;
  } else {
    return CLASS_E;
  }
}

// Function to get the subnet mask
char *getSubnetMask(int networkClass) {
  switch (networkClass) {
    case CLASS_A:
      return SUBNET_MASK_CLASS_A;
    case CLASS_B:
      return SUBNET_MASK_CLASS_B;
    case CLASS_C:
      return SUBNET_MASK_CLASS_C;
    case CLASS_D:
      return SUBNET_MASK_CLASS_D;
    case CLASS_E:
      return SUBNET_MASK_CLASS_E;
    default:
      return NULL;
  }
}

// Function to calculate the number of hosts per subnet
unsigned long getNumberOfHostsPerSubnet(int subnetMask) {
  unsigned long mask = 0xFFFFFFFF << (32 - subnetMask);
  return ~mask;
}

// Function to calculate the number of subnets
unsigned long getNumberOfSubnets(int subnetMask) {
  return pow(2, (32 - subnetMask));
}

// Function to print the subnet calculator results
void printSubnetCalculatorResults(unsigned long ipAddress, int subnetMask) {
  int networkClass = getNetworkClass(ipAddress);
  char *subnetMaskString = getSubnetMask(networkClass);
  unsigned long numberOfHostsPerSubnet = getNumberOfHostsPerSubnet(subnetMask);
  unsigned long numberOfSubnets = getNumberOfSubnets(subnetMask);

  printf("IP Address: %lu\n", ipAddress);
  printf("Network Class: %d\n", networkClass);
  printf("Subnet Mask: %s\n", subnetMaskString);
  printf("Number of Hosts per Subnet: %lu\n", numberOfHostsPerSubnet);
  printf("Number of Subnets: %lu\n", numberOfSubnets);
}

int main() {
  // Get the IP address and subnet mask from the user
  unsigned long ipAddress;
  int subnetMask;

  printf("Enter the IP address: ");
  scanf("%lu", &ipAddress);

  printf("Enter the subnet mask: ");
  scanf("%d", &subnetMask);

  // Print the subnet calculator results
  printSubnetCalculatorResults(ipAddress, subnetMask);

  return 0;
}