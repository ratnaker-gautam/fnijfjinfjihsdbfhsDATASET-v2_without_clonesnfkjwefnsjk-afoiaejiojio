//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Declare our variables
  unsigned int ip_address, subnet_mask, network_address, broadcast_address, subnet_size, host_range;
  char *ip_address_str, *subnet_mask_str;
  int cidr_notation, subnet_class;
  double subnet_bits;

  // Get the IP address from the user
  printf("Enter your IP address: ");
  scanf("%s", ip_address_str);

  // Convert the IP address to an integer
  ip_address = inet_addr(ip_address_str);

  // Get the subnet mask from the user
  printf("Enter your subnet mask: ");
  scanf("%s", subnet_mask_str);

  // Convert the subnet mask to an integer
  subnet_mask = inet_addr(subnet_mask_str);

  // Calculate the network address
  network_address = ip_address & subnet_mask;

  // Calculate the broadcast address
  broadcast_address = network_address | ~subnet_mask;

  // Calculate the subnet size
  subnet_bits = log2(ntohl(subnet_mask));
  subnet_size = pow(2, 32 - subnet_bits);

  // Calculate the host range
  host_range = subnet_size - 2;

  // Determine the subnet class
  if (subnet_bits <= 8) {
    subnet_class = 'A';
  } else if (subnet_bits <= 16) {
    subnet_class = 'B';
  } else if (subnet_bits <= 24) {
    subnet_class = 'C';
  } else {
    subnet_class = 'D';
  }

  // Print the results
  printf("---------------------------------------------------------\n");
  printf("IP Address:\t\t%s\n", ip_address_str);
  printf("Subnet Mask:\t\t%s\n", subnet_mask_str);
  printf("Network Address:\t%s\n", inet_ntoa(network_address));
  printf("Broadcast Address:\t%s\n", inet_ntoa(broadcast_address));
  printf("Subnet Size:\t\t%u\n", subnet_size);
  printf("Host Range:\t\t%u\n", host_range);
  printf("Subnet Class:\t\t%c\n", subnet_class);
  printf("---------------------------------------------------------\n");

  return 0;
}