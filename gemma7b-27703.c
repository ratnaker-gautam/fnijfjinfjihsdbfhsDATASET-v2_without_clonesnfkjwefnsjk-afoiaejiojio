//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main()
{
    char subnet_mask[16] = "255.255.255.0";
    int subnet_mask_length = 32;
    char host_address[16] = "10.10.10.1";
    int host_address_length = 4;
    int network_address_length = 0;
    char network_address[16] = "";
    int broadcast_address_length = 0;
    char broadcast_address[16] = "";
    int usable_hosts_count = 0;

    // Calculate network address length
    network_address_length = subnet_mask_length - host_address_length;

    // Calculate network address
    network_address[0] = (unsigned char)(subnet_mask_length - network_address_length) & 0xFF;
    network_address[1] = (unsigned char)(subnet_mask_length - network_address_length) >> 8 & 0xFF;
    network_address[2] = (unsigned char)host_address[0] & 0xFF;
    network_address[3] = (unsigned char)host_address[1] & 0xFF;
    network_address[4] = (unsigned char)host_address[2] & 0xFF;
    network_address[5] = (unsigned char)host_address[3] & 0xFF;

    // Calculate broadcast address length
    broadcast_address_length = network_address_length + 1;

    // Calculate broadcast address
    broadcast_address[0] = (unsigned char)(subnet_mask_length - network_address_length) & 0xFF;
    broadcast_address[1] = (unsigned char)(subnet_mask_length - network_address_length) >> 8 & 0xFF;
    broadcast_address[2] = (unsigned char)host_address[0] & 0xFF;
    broadcast_address[3] = (unsigned char)host_address[1] & 0xFF;
    broadcast_address[4] = (unsigned char)host_address[2] & 0xFF;
    broadcast_address[5] = (unsigned char)host_address[3] & 0xFF;
    broadcast_address[6] = 255;

    // Calculate usable hosts count
    usable_hosts_count = pow(2, 32 - subnet_mask_length) - 2;

    // Print results
    printf("Subnet Mask: %s\n", subnet_mask);
    printf("Host Address: %s\n", host_address);
    printf("Network Address: %s\n", network_address);
    printf("Broadcast Address: %s\n", broadcast_address);
    printf("Usable Hosts Count: %d\n", usable_hosts_count);

    return 0;
}