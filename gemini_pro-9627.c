//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of subnets
#define MAX_SUBNETS 1000

// Define the maximum number of hosts per subnet
#define MAX_HOSTS 256

// Define the structure of a subnet
typedef struct subnet {
  char *name;
  char *address;
  int prefix;
  int hosts;
} subnet;

// Define the function to calculate the network address
char *calculate_network_address(char *address, int prefix) {
  // Convert the address to binary
  char binary[32];
  for (int i = 0; i < 32; i++) {
    binary[i] = (address[i / 8] & (1 << (i % 8))) ? '1' : '0';
  }

  // Apply the prefix mask
  for (int i = prefix; i < 32; i++) {
    binary[i] = '0';
  }

  // Convert the binary address back to decimal
  char decimal[32];
  for (int i = 0; i < 32; i++) {
    decimal[i] = (binary[i] == '1') ? '1' : '0';
  }

  // Return the network address
  return decimal;
}

// Define the function to calculate the broadcast address
char *calculate_broadcast_address(char *address, int prefix) {
  // Convert the address to binary
  char binary[32];
  for (int i = 0; i < 32; i++) {
    binary[i] = (address[i / 8] & (1 << (i % 8))) ? '1' : '0';
  }

  // Apply the prefix mask
  for (int i = prefix; i < 32; i++) {
    binary[i] = '1';
  }

  // Convert the binary address back to decimal
  char decimal[32];
  for (int i = 0; i < 32; i++) {
    decimal[i] = (binary[i] == '1') ? '1' : '0';
  }

  // Return the broadcast address
  return decimal;
}

// Define the function to calculate the number of hosts per subnet
int calculate_hosts(int prefix) {
  return pow(2, 32 - prefix) - 2;
}

// Define the function to print the subnet information
void print_subnet(subnet subnet) {
  printf("Subnet: %s\n", subnet.name);
  printf("Address: %s\n", subnet.address);
  printf("Prefix: %d\n", subnet.prefix);
  printf("Hosts: %d\n\n", subnet.hosts);
}

// Define the main function
int main() {
  // Declare the array of subnets
  subnet subnets[MAX_SUBNETS];

  // Get the number of subnets
  int num_subnets;
  printf("Enter the number of subnets: ");
  scanf("%d", &num_subnets);

  // Get the information for each subnet
  for (int i = 0; i < num_subnets; i++) {
    // Get the subnet name
    char name[256];
    printf("Enter the name of subnet %d: ", i + 1);
    scanf("%s", name);

    // Get the subnet address
    char address[32];
    printf("Enter the address of subnet %d: ", i + 1);
    scanf("%s", address);

    // Get the subnet prefix
    int prefix;
    printf("Enter the prefix of subnet %d: ", i + 1);
    scanf("%d", &prefix);

    // Calculate the number of hosts per subnet
    int hosts = calculate_hosts(prefix);

    // Store the subnet information in the array
    subnets[i].name = strdup(name);
    subnets[i].address = strdup(address);
    subnets[i].prefix = prefix;
    subnets[i].hosts = hosts;
  }

  // Print the subnet information
  for (int i = 0; i < num_subnets; i++) {
    print_subnet(subnets[i]);
  }

  // Free the memory allocated for the subnets
  for (int i = 0; i < num_subnets; i++) {
    free(subnets[i].name);
    free(subnets[i].address);
  }

  return 0;
}