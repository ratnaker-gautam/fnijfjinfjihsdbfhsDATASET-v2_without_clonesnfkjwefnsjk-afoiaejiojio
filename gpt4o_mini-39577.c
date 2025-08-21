//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_IP_LENGTH 15
#define MAX_SUBNET_LENGTH 2

// Function prototypes
void parse_ip(const char *ip_addr, int *octets);
void parse_cidr(const char *cidr, int *subnet_mask);
int calculate_subnet(int *octets, int subnet_mask, int *subnet_o);
void calculate_broadcast(int *subnet_o, int *broadcast_o);
void calculate_valid_hosts(int subnet_mask);

int main() {
    char ip_input[MAX_IP_LENGTH + 1];
    char cidr_input[MAX_SUBNET_LENGTH + 1];
    int octets[4] = {0, 0, 0, 0};
    int subnet_mask = 0;
    int subnet_o[4] = {0, 0, 0, 0};
    int broadcast_o[4] = {0, 0, 0, 0};

    printf("🌐 Surprise! Welcome to the C Subnet Calculator! 🎉\n");

    // Get IP address from user
    printf("Please enter an IP address (e.g., 192.168.1.1): ");
    fgets(ip_input, sizeof(ip_input), stdin);
    ip_input[strcspn(ip_input, "\n")] = 0; // Remove newline character

    // Get CIDR notation from user
    printf("Now enter the CIDR notation (e.g., /24): ");
    fgets(cidr_input, sizeof(cidr_input), stdin);
    cidr_input[strcspn(cidr_input, "\n")] = 0; // Remove newline character

    // Parse IP address and CIDR notation
    parse_ip(ip_input, octets);
    parse_cidr(cidr_input, &subnet_mask);

    // Calculate the subnet
    if (calculate_subnet(octets, subnet_mask, subnet_o)) {
        printf("🌟 The subnet is: %d.%d.%d.%d/%d\n", subnet_o[0], subnet_o[1], subnet_o[2], subnet_o[3], subnet_mask);
    } else {
        printf("🚫 Invalid subnet calculation!\n");
        return 1;
    }

    // Calculate the broadcast address
    calculate_broadcast(subnet_o, broadcast_o);
    printf("📡 The broadcast address is: %d.%d.%d.%d\n", broadcast_o[0], broadcast_o[1], broadcast_o[2], broadcast_o[3]);

    // Calculate valid hosts
    calculate_valid_hosts(subnet_mask);
    
    return 0;
}

void parse_ip(const char *ip_addr, int *octets) {
    char *token;
    char ip_copy[MAX_IP_LENGTH + 1];
    strcpy(ip_copy, ip_addr);
    
    token = strtok(ip_copy, ".");
    int index = 0;

    while (token != NULL && index < 4) {
        octets[index++] = atoi(token);
        token = strtok(NULL, ".");
    }

    // Handling unexpected number of octets
    if (index < 4) {
        printf("⚠️ Note: IP Address has fewer than 4 octets. Assuming 0s for missing octets!\n");
        for (; index < 4; index++) {
            octets[index] = 0;
        }
    }
}

void parse_cidr(const char *cidr, int *subnet_mask) {
    if (cidr[0] == '/') {
        *subnet_mask = atoi(&cidr[1]);
        printf("💡 Subnet Mask parsed: %d\n", *subnet_mask);
    } else {
        printf("⚠️ Invalid CIDR input! Defaulting to /24.\n");
        *subnet_mask = 24;
    }
}

int calculate_subnet(int *octets, int subnet_mask, int *subnet_o) {
    if (subnet_mask > 32 || subnet_mask < 0) {
        return 0; // Invalid subnet mask
    }

    int bit_mask = 0xFFFFFFFF << (32 - subnet_mask);
    subnet_o[0] = (octets[0] & (bit_mask >> 24)) & 0xFF;
    subnet_o[1] = (octets[1] & (bit_mask >> 16)) & 0xFF;
    subnet_o[2] = (octets[2] & (bit_mask >> 8)) & 0xFF;
    subnet_o[3] = (octets[3] & bit_mask) & 0xFF;
    
    return 1; // Successful calculation
}

void calculate_broadcast(int *subnet_o, int *broadcast_o) {
    broadcast_o[0] = subnet_o[0] | (255 ^ (255 << (8 - 24 % 8)));
    broadcast_o[1] = subnet_o[1] | (255 ^ (255 << (8 - 24 % 8)));
    broadcast_o[2] = subnet_o[2] | (255 ^ (255 << (8 - 24 % 8)));
    broadcast_o[3] = subnet_o[3] | (255 ^ (255 << (8 - 24 % 8)));
}

void calculate_valid_hosts(int subnet_mask) {
    int total_hosts = pow(2, 32 - subnet_mask);
    int valid_hosts = total_hosts - 2; // Exclude network and broadcast addresses
    printf("🔑 Number of valid hosts: %d\n", valid_hosts);
}