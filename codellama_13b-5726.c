//Code Llama-13B DATASET v1.0 Category: Subnet Calculator ; Style: multivariable
// Subnet Calculator
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function prototypes
bool isValidIPAddress(char *ipAddress);
bool isValidSubnetMask(char *subnetMask);
int calculateSubnetAddress(char *ipAddress, char *subnetMask);
int calculateBroadcastAddress(char *ipAddress, char *subnetMask);
int calculateTotalHosts(char *subnetMask);

int main() {
  // Declare variables
  char ipAddress[16];
  char subnetMask[16];
  int subnetAddress;
  int broadcastAddress;
  int totalHosts;

  // Get user input
  printf("Enter IP address: ");
  fgets(ipAddress, sizeof(ipAddress), stdin);
  printf("Enter subnet mask: ");
  fgets(subnetMask, sizeof(subnetMask), stdin);

  // Validate user input
  if (!isValidIPAddress(ipAddress) || !isValidSubnetMask(subnetMask)) {
    printf("Invalid IP address or subnet mask.\n");
    return 1;
  }

  // Calculate subnet address
  subnetAddress = calculateSubnetAddress(ipAddress, subnetMask);
  // Calculate broadcast address
  broadcastAddress = calculateBroadcastAddress(ipAddress, subnetMask);
  // Calculate total hosts
  totalHosts = calculateTotalHosts(subnetMask);

  // Print results
  printf("Subnet address: %d.%d.%d.%d\n", subnetAddress >> 24, (subnetAddress >> 16) & 0xFF, (subnetAddress >> 8) & 0xFF, subnetAddress & 0xFF);
  printf("Broadcast address: %d.%d.%d.%d\n", broadcastAddress >> 24, (broadcastAddress >> 16) & 0xFF, (broadcastAddress >> 8) & 0xFF, broadcastAddress & 0xFF);
  printf("Total hosts: %d\n", totalHosts);

  return 0;
}

// Function definitions
bool isValidIPAddress(char *ipAddress) {
  int i = 0;
  char *token = strtok(ipAddress, ".");

  while (token != NULL) {
    int value = atoi(token);
    if (value < 0 || value > 255) {
      return false;
    }
    token = strtok(NULL, ".");
    i++;
  }

  return i == 4;
}

bool isValidSubnetMask(char *subnetMask) {
  int i = 0;
  char *token = strtok(subnetMask, ".");

  while (token != NULL) {
    int value = atoi(token);
    if (value < 0 || value > 255) {
      return false;
    }
    token = strtok(NULL, ".");
    i++;
  }

  return i == 4;
}

int calculateSubnetAddress(char *ipAddress, char *subnetMask) {
  int ip = atoi(ipAddress);
  int subnet = atoi(subnetMask);

  return (ip & subnet);
}

int calculateBroadcastAddress(char *ipAddress, char *subnetMask) {
  int ip = atoi(ipAddress);
  int subnet = atoi(subnetMask);

  return (ip | ~subnet);
}

int calculateTotalHosts(char *subnetMask) {
  int subnet = atoi(subnetMask);

  return (pow(2, 32 - subnet) - 2);
}