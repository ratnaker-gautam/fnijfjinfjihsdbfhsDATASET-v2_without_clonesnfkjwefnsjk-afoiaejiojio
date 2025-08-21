//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_LENGTH 8

// Function to calculate the number of subnets and hosts per subnet
void calc_subnets(int num_hosts, int subnet_mask_length, int *num_subnets, int *hosts_per_subnet) {
    // Calculate the number of subnets
    int num_bits = 32 - subnet_mask_length;
    *num_subnets = pow(2, num_bits) - 2;

    // Calculate the number of hosts per subnet
    *hosts_per_subnet = pow(2, subnet_mask_length) - 2;

    // Check if the number of hosts is greater than the number of hosts per subnet
    if (num_hosts > (*hosts_per_subnet * (*num_subnets))) {
        printf("Error: Not enough subnets to accommodate the given number of hosts.\n");
        exit(1);
    }
}

// Function to print the subnet details
void print_subnets(int num_subnets, int hosts_per_subnet, char *subnet_mask) {
    int i;
    for (i = 0; i < num_subnets; i++) {
        printf("Subnet %d: ", i + 1);
        printf("%s.%d\n", subnet_mask, i * hosts_per_subnet);
    }
}

// Main function to get user input and calculate the subnets
int main() {
    int num_hosts, subnet_mask_length;
    char subnet_mask[MAX_SUBNET_LENGTH + 1];

    // Get the number of hosts from the user
    printf("Enter the number of hosts: ");
    scanf("%d", &num_hosts);

    // Get the subnet mask length from the user
    printf("Enter the subnet mask length (in bits): ");
    scanf("%d", &subnet_mask_length);

    // Get the subnet mask from the user
    printf("Enter the subnet mask (in dotted decimal format): ");
    scanf("%s", subnet_mask);

    // Calculate the number of subnets and hosts per subnet
    int num_subnets, hosts_per_subnet;
    calc_subnets(num_hosts, subnet_mask_length, &num_subnets, &hosts_per_subnet);

    // Print the subnet details
    printf("Number of subnets: %d\n", num_subnets);
    printf("Hosts per subnet: %d\n", hosts_per_subnet);
    print_subnets(num_subnets, hosts_per_subnet, subnet_mask);

    return 0;
}