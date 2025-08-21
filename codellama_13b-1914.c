//Code Llama-13B DATASET v1.0 Category: Subnet Calculator ; Style: protected
/*
 * Subnet Calculator
 *
 * This program calculates the number of subnets in a given IP address range.
 *
 * Usage:
 *   ./subnet_calculator <start_ip> <end_ip>
 *
 * Example:
 *   ./subnet_calculator 192.168.1.0 192.168.1.255
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IPV4_ADDRESS_LEN 4

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <start_ip> <end_ip>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  char *start_ip = argv[1];
  char *end_ip = argv[2];

  unsigned char start_addr[IPV4_ADDRESS_LEN], end_addr[IPV4_ADDRESS_LEN];

  if (inet_pton(AF_INET, start_ip, start_addr) != 1) {
    fprintf(stderr, "Invalid start IP address: %s\n", start_ip);
    exit(EXIT_FAILURE);
  }

  if (inet_pton(AF_INET, end_ip, end_addr) != 1) {
    fprintf(stderr, "Invalid end IP address: %s\n", end_ip);
    exit(EXIT_FAILURE);
  }

  unsigned int start_addr_int = *(unsigned int *)start_addr;
  unsigned int end_addr_int = *(unsigned int *)end_addr;

  unsigned int subnet_count = 0;

  for (unsigned int i = start_addr_int; i <= end_addr_int; i++) {
    unsigned char addr[IPV4_ADDRESS_LEN];
    *(unsigned int *)addr = i;

    if (addr[0] == start_addr[0] && addr[1] == start_addr[1]) {
      subnet_count++;
    }
  }

  printf("Number of subnets: %u\n", subnet_count);

  return 0;
}