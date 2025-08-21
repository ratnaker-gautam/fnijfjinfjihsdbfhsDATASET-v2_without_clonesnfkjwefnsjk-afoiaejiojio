//Code Llama-13B DATASET v1.0 Category: Subnet Calculator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the subnet mask from a given IP address and number of subnets
void calculate_subnet_mask(char *ip_address, int num_subnets, char *subnet_mask) {
  // Convert the IP address to an integer
  int ip_int = ip_address_to_int(ip_address);

  // Calculate the subnet mask
  int subnet_mask_int = (ip_int & 0xFFFFFFFF) ^ (num_subnets - 1);

  // Convert the subnet mask back to a string
  int_to_ip_address(subnet_mask_int, subnet_mask);
}

// Function to convert an IP address string to an integer
int ip_address_to_int(char *ip_address) {
  // Split the IP address into its four octets
  char *octets[4];
  split_string(ip_address, '.', octets);

  // Convert each octet to an integer
  int ip_int = 0;
  for (int i = 0; i < 4; i++) {
    ip_int += atoi(octets[i]) * (1 << (3 - i) * 8);
  }

  return ip_int;
}

// Function to convert an integer to an IP address string
void int_to_ip_address(int ip_int, char *ip_address) {
  // Convert the integer to its octet representation
  char octets[4];
  for (int i = 0; i < 4; i++) {
    octets[i] = (char)((ip_int >> (3 - i) * 8) & 0xFF);
  }

  // Convert the octets to a string
  sprintf(ip_address, "%d.%d.%d.%d", octets[0], octets[1], octets[2], octets[3]);
}

// Function to split a string into substrings based on a delimiter
void split_string(char *string, char delimiter, char *substrings[]) {
  // Initialize the substrings array
  int i = 0;
  while (string[i] != '\0') {
    if (string[i] == delimiter) {
      substrings[i] = string + i + 1;
    }
    i++;
  }
}

int main() {
  // Test the subnet calculator
  char ip_address[] = "192.168.1.1";
  int num_subnets = 4;
  char subnet_mask[16];
  calculate_subnet_mask(ip_address, num_subnets, subnet_mask);
  printf("Subnet mask for %s with %d subnets is %s\n", ip_address, num_subnets, subnet_mask);
  return 0;
}