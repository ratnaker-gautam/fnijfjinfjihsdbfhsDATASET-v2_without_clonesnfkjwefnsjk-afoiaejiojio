//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SUBNETS 16
#define MAX_HOSTS 256
#define SUBNET_MASK_LENGTH 32

struct Subnet {
    char network[16];
    char mask[16];
    char broadcast[16];
    int total_hosts;
};

void convert_to_binary(int num, char *binary) {
    for (int i = 0; i < 8; i++) {
        binary[7 - i] = (num & (1 << i)) ? '1' : '0';
    }
    binary[8] = '\0';
}

void calculate_subnet(struct Subnet *subnet_info, const char* ip, int subnet_mask) {
    unsigned int ip_parts[4];
    unsigned int network_parts[4];
    unsigned int broadcast_parts[4];

    sscanf(ip, "%u.%u.%u.%u", &ip_parts[0], &ip_parts[1], &ip_parts[2], &ip_parts[3]);

    int mask_length = subnet_mask;
    subnet_info->total_hosts = (int)pow(2, (32 - mask_length)) - 2;

    int mask = ~((1 << (32 - mask_length)) - 1);
    
    // Calculate network address
    unsigned int network = (*(unsigned int *)ip_parts) & mask;
    network_parts[0] = (network >> 24) & 0xFF;
    network_parts[1] = (network >> 16) & 0xFF;
    network_parts[2] = (network >> 8) & 0xFF;
    network_parts[3] = network & 0xFF;

    // Calculate broadcast address
    unsigned int broadcast = network | ~mask;
    broadcast_parts[0] = (broadcast >> 24) & 0xFF;
    broadcast_parts[1] = (broadcast >> 16) & 0xFF;
    broadcast_parts[2] = (broadcast >> 8) & 0xFF;
    broadcast_parts[3] = broadcast & 0xFF;

    sprintf(subnet_info->network, "%u.%u.%u.%u", network_parts[0], network_parts[1], network_parts[2], network_parts[3]);
    sprintf(subnet_info->mask, "%d", subnet_mask);
    sprintf(subnet_info->broadcast, "%u.%u.%u.%u", broadcast_parts[0], broadcast_parts[1], broadcast_parts[2], broadcast_parts[3]);
}

void print_subnet_info(struct Subnet *subnet_info) {
    printf("== Subnet Information ==\n");
    printf("Network Address: %s\n", subnet_info->network);
    printf("Subnet Mask: /%s\n", subnet_info->mask);
    printf("Broadcast Address: %s\n", subnet_info->broadcast);
    printf("Total Usable Hosts: %d\n", subnet_info->total_hosts);
    printf("========================\n");
}

void futuristic_display() {
    printf("\n==============================\n");
    printf("=== Futuristic Subnet Tool ===\n");
    printf("==============================\n\n");
    printf("Welcome to the Subnet Calculator v2.0\n");
    printf("Calculating the cosmic pathways of IP subnetwork...\n");
    printf("Initializing quantum processors...\n\n");
}

int main() {
    futuristic_display();

    struct Subnet subnet_info;
    char ip[16];
    int subnet_mask;

    printf("Enter an IPv4 Address (e.g., 192.168.1.1): ");
    scanf("%15s", ip);
    printf("Enter Subnet Mask Length (bits, e.g. 24): ");
    scanf("%d", &subnet_mask);

    if (subnet_mask < 1 || subnet_mask > 30) {
        printf("Invalid subnet mask length. Please use values between 1 and 30.\n");
        return EXIT_FAILURE;
    }

    calculate_subnet(&subnet_info, ip, subnet_mask);
    print_subnet_info(&subnet_info);

    // Display binary representation for each octet of the IP and subnet mask
    char binary_ip[8 * 4 + 4] = {0};
    char binary_mask[8 + 1] = {0};
    
    printf("Binary Representation:\n");
    for (int i = 0; i < 4; i++) {
        char binary[9] = {0};
        convert_to_binary((unsigned int)(*(unsigned char *)(ip + i)), binary);
        
        strcat(binary_ip, binary);
        strcat(binary_ip, ".");
        
        if (i == 3) {
            binary_ip[strlen(binary_ip) - 1] = '\0'; // Remove last dot
        }
    }
    convert_to_binary(subnet_mask, binary_mask);

    printf("IP Address:   %s\n", binary_ip);
    printf("Subnet Mask:  %s\n", binary_mask);

    printf("Thank you for using the Futuristic Subnet Tool! Until next time!\n");

    return EXIT_SUCCESS;
}