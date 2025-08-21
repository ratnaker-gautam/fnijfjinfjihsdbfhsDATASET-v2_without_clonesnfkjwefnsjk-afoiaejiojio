//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char subnet_mask[MAX_BUFFER_SIZE];
    char network_address[MAX_BUFFER_SIZE];
    int subnet_mask_length;
    int network_address_length;
    int num_hosts;

    printf("Enter subnet mask (e.g. 255.255.255.0): ");
    fgets(subnet_mask, MAX_BUFFER_SIZE, stdin);

    printf("Enter network address (e.g. 192.168.1.1): ");
    fgets(network_address, MAX_BUFFER_SIZE, stdin);

    subnet_mask_length = get_subnet_mask_length(subnet_mask);
    network_address_length = get_network_address_length(network_address);

    num_hosts = calculate_num_hosts(subnet_mask_length, network_address_length);

    printf("Number of hosts in subnet: %d\n", num_hosts);

    return 0;
}

int get_subnet_mask_length(char *subnet_mask)
{
    int length = 0;

    while (*subnet_mask)
    {
        subnet_mask++;
        length++;
    }

    return length;
}

int get_network_address_length(char *network_address)
{
    int length = 0;

    while (*network_address)
    {
        network_address++;
        length++;
    }

    return length;
}

int calculate_num_hosts(int subnet_mask_length, int network_address_length)
{
    int num_hosts = pow(2, 32 - subnet_mask_length - network_address_length) - 2;

    return num_hosts;
}