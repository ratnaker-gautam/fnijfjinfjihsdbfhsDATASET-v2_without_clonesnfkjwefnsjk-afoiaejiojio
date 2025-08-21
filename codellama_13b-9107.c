//Code Llama-13B DATASET v1.0 Category: Subnet Calculator ; Style: Linus Torvalds
/*
 * Subnet Calculator
 *
 * Calculate the subnet mask and network ID for a given IP address.
 *
 * Usage:
 *  subnet_calc <ip_address>
 *
 * Example:
 *  subnet_calc 192.168.1.0
 *
 * Author: Linus Torvalds
 * Date: 2023-03-10
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 2) {
        printf("Usage: subnet_calc <ip_address>\n");
        return 1;
    }

    // Get the IP address from the command line arguments
    char *ip_address = argv[1];

    // Convert the IP address to a binary string
    char binary_ip[16];
    inet_pton(AF_INET, ip_address, binary_ip);

    // Calculate the subnet mask and network ID
    int subnet_mask = 0;
    int network_id = 0;
    for (int i = 0; i < 4; i++) {
        subnet_mask |= (binary_ip[i] == '1') << (3 - i);
        network_id |= (binary_ip[i] == '0') << (3 - i);
    }

    // Convert the subnet mask and network ID to dotted decimal notation
    char subnet_mask_str[16];
    char network_id_str[16];
    inet_ntop(AF_INET, &subnet_mask, subnet_mask_str, 16);
    inet_ntop(AF_INET, &network_id, network_id_str, 16);

    // Print the results
    printf("Subnet Mask: %s\n", subnet_mask_str);
    printf("Network ID: %s\n", network_id_str);

    return 0;
}