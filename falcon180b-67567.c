//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main() {
    int num_subnets;
    int num_hosts;
    int bits_per_subnet;
    int bits_per_host;
    int num_bits;
    int i;
    int j;

    // Prompt user for number of subnets
    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    // Calculate number of hosts per subnet
    num_hosts = pow(2, 8) - 2;

    // Calculate number of bits per subnet
    bits_per_subnet = log2(num_hosts);

    // Calculate number of bits per host
    bits_per_host = log2(num_hosts);

    // Calculate total number of bits
    num_bits = num_subnets * bits_per_subnet + num_subnets * bits_per_host;

    // Calculate first subnet address
    int first_subnet_address = 0;

    // Calculate last subnet address
    int last_subnet_address = pow(2, num_bits) - 1;

    // Calculate first host address
    int first_host_address = first_subnet_address + bits_per_subnet;

    // Calculate last host address
    int last_host_address = last_subnet_address - bits_per_host;

    // Calculate broadcast address
    int broadcast_address = last_host_address | (~(0xff << bits_per_host));

    // Display subnet information
    printf("Number of subnets: %d\n", num_subnets);
    printf("Number of hosts per subnet: %d\n", num_hosts);
    printf("Number of bits per subnet: %d\n", bits_per_subnet);
    printf("Number of bits per host: %d\n", bits_per_host);
    printf("Total number of bits: %d\n", num_bits);
    printf("First subnet address: %d\n", first_subnet_address);
    printf("Last subnet address: %d\n", last_subnet_address);
    printf("First host address: %d\n", first_host_address);
    printf("Last host address: %d\n", last_host_address);
    printf("Broadcast address: %d\n", broadcast_address);

    return 0;
}