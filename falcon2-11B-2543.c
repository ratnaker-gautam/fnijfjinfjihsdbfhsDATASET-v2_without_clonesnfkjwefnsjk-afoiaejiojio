//Falcon2-11B DATASET v1.0 Category: Subnet Calculator ; Style: single-threaded
#include <stdio.h>
#include <string.h>

// Function to calculate subnet mask
void calculate_subnet_mask(char* ip, char* subnet_mask) {
    int mask_len = strlen(subnet_mask);
    int ip_len = strlen(ip);

    // Convert subnet mask to binary
    char binary_subnet_mask[mask_len+1];
    for(int i=0; i<mask_len; i++) {
        binary_subnet_mask[i] = (subnet_mask[i] == '1')? '1' : '0';
    }
    binary_subnet_mask[mask_len] = '\0';

    // Convert IP to binary
    char binary_ip[ip_len+1];
    for(int i=0; i<ip_len; i++) {
        binary_ip[i] = (ip[i] == '1')? '1' : '0';
    }
    binary_ip[ip_len] = '\0';

    // Calculate subnet mask bits
    int subnet_mask_bits = 32 - mask_len;

    // Calculate network bits
    int network_bits = subnet_mask_bits - (ip_len - binary_ip[ip_len-1] == '1'? 1 : 0);

    // Calculate broadcast bits
    int broadcast_bits = subnet_mask_bits - network_bits;

    // Calculate host bits
    int host_bits = ip_len - (network_bits + broadcast_bits);

    // Convert back to decimal
    char decimal_subnet_mask[mask_len+1];
    for(int i=0; i<mask_len; i++) {
        decimal_subnet_mask[i] = (binary_subnet_mask[i] == '1')? '1' : '0';
    }
    decimal_subnet_mask[mask_len] = '\0';

    printf("Subnet Mask: %s\n", decimal_subnet_mask);
    printf("Network Bits: %d\n", network_bits);
    printf("Broadcast Bits: %d\n", broadcast_bits);
    printf("Host Bits: %d\n", host_bits);
}

int main() {
    char ip[] = "192.168.1.1";
    char subnet_mask[] = "255.255.255.0";

    calculate_subnet_mask(ip, subnet_mask);

    return 0;
}