//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NETMASK 32
#define IP_PARTS 4

// Function prototypes
void print_ip(const char *ip);
int validate_ip(const char *ip);
int calculate_subnet(const char *ip, int subnet_mask);
void display_subnet_info(const char *ip, int subnet_mask);
void convert_to_binary(unsigned char num, char *binary);

int main() {
    char ip[16];
    int subnet_mask;

    printf("Welcome to the Visionary C Subnet Calculator!\n");
    printf("-------------------------------------------------\n");
    
    // Input IP
    printf("Enter the IP address (e.g., 192.168.1.1): ");
    scanf("%15s", ip);

    // Validate IP
    if (validate_ip(ip) == 0) {
        printf("Invalid IP address format. Please try again.\n");
        return 1;
    }

    // Input Subnet Mask
    printf("Enter the subnet mask (e.g., 24): ");
    scanf("%d", &subnet_mask);

    // Validate subnet mask
    if (subnet_mask < 0 || subnet_mask > MAX_NETMASK) {
        printf("Invalid subnet mask. Please enter a value between 0 and 32.\n");
        return 1;
    }

    // Display subnet information
    display_subnet_info(ip, subnet_mask);

    return 0;
}

// Validate IP address format
int validate_ip(const char *ip) {
    int parts[IP_PARTS];
    return sscanf(ip, "%d.%d.%d.%d", &parts[0], &parts[1], &parts[2], &parts[3]) == IP_PARTS &&
           parts[0] >= 0 && parts[0] <= 255 &&
           parts[1] >= 0 && parts[1] <= 255 &&
           parts[2] >= 0 && parts[2] <= 255 &&
           parts[3] >= 0 && parts[3] <= 255;
}

// Calculate and display subnet information
void display_subnet_info(const char *ip, int subnet_mask) {
    unsigned char network[IP_PARTS] = {0};
    unsigned char broadcast[IP_PARTS] = {0};

    // Calculate Subnet
    if (calculate_subnet(ip, subnet_mask) == 0) {
        printf("Error calculating the subnet information.\n");
        return;
    }

    // Calculate Network and Broadcast addresses
    int num_hosts = pow(2, (MAX_NETMASK - subnet_mask)) - 2;
    for (int i = 0; i < IP_PARTS; i++) {
        network[i] = (unsigned char)(ip[i] & (255 << (8 - subnet_mask % 8)));
        broadcast[i] = (unsigned char)(ip[i] | (255 >> (subnet_mask % 8)));
    }

    printf("-------------------------------------------------\n");
    printf("Input IP Address: ");
    print_ip(ip);
    printf("Subnet Mask: /%d\n", subnet_mask);
    printf("Total Hosts Available: %d\n", num_hosts);
    printf("Network Address: ");
    print_ip((char *)network);
    printf("Broadcast Address: ");
    print_ip((char *)broadcast);
    printf("-------------------------------------------------\n");
}

// Calculate the subnet by converting IP to binary
int calculate_subnet(const char *ip, int subnet_mask) {
    unsigned char ip_parts[IP_PARTS];
    int result = sscanf(ip, "%hhu.%hhu.%hhu.%hhu", &ip_parts[0], &ip_parts[1], &ip_parts[2], &ip_parts[3]);
    return result == IP_PARTS;
}

// Print an IP address
void print_ip(const char *ip) {
    unsigned char ip_parts[IP_PARTS] = {0};
    sscanf(ip, "%hhu.%hhu.%hhu.%hhu", &ip_parts[0], &ip_parts[1], &ip_parts[2], &ip_parts[3]);
    printf("%hhu.%hhu.%hhu.%hhu\n", ip_parts[0], ip_parts[1], ip_parts[2], ip_parts[3]);
}