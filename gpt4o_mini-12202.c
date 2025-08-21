//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_SUBNETS 30
#define IP_ADDR_LENGTH 16
#define MAX_OCTET 255

typedef struct Subnet {
    char cidr[4]; // CIDR notation
    char addr[IP_ADDR_LENGTH]; // Subnet address
    char mask[IP_ADDR_LENGTH]; // Subnet mask
    char broadcast[IP_ADDR_LENGTH]; // Broadcast address
    int hosts; // Number of usable hosts
} Subnet;

// Function to calculate the subnet mask from CIDR
void calculate_mask(char *cidr, char *mask) {
    int prefix = atoi(cidr);
    int i;
    
    unsigned int mask_int = (prefix == 0) ? 0 : ~((1 << (32 - prefix)) - 1);
    
    sprintf(mask, "%d.%d.%d.%d", 
            (mask_int >> 24) & MAX_OCTET, 
            (mask_int >> 16) & MAX_OCTET, 
            (mask_int >> 8) & MAX_OCTET, 
            mask_int & MAX_OCTET);
}

// Function to calculate broadcasting address
void calculate_broadcast(char *addr, char *mask, char *broadcast) {
    struct in_addr addr_in, mask_in, broadcast_in;

    inet_pton(AF_INET, addr, &addr_in);
    inet_pton(AF_INET, mask, &mask_in);

    broadcast_in.s_addr = addr_in.s_addr | ~mask_in.s_addr;

    inet_ntop(AF_INET, &broadcast_in, broadcast, IP_ADDR_LENGTH);
}

// Function to calculate number of usable hosts
int calculate_hosts(char *cidr) {
    int prefix = atoi(cidr);
    return (1 << (32 - prefix)) - 2; // Total - Network - Broadcast
}

// Function to display subnet details
void display_subnet(Subnet *subnet) {
    printf("Subnet: %s/%s\n", subnet->addr, subnet->cidr);
    printf("Subnet Mask: %s\n", subnet->mask);
    printf("Broadcast Address: %s\n", subnet->broadcast);
    printf("Usable Hosts: %d\n", subnet->hosts);
    printf("-----------------------------\n");
}

int main() {
    Subnet subnets[MAX_SUBNETS];
    int subnet_count = 0;

    printf("Welcome to the Subnet Calculator!\n");
    printf("Please enter your subnet in CIDR format (e.g., 192.168.1.0/24)\n");

    while (subnet_count < MAX_SUBNETS) {
        char input[IP_ADDR_LENGTH + 4]; // Buffer to hold input

        printf("Enter Subnet (%d/%d): ", subnet_count + 1, MAX_SUBNETS);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit if user wants to quit
        }

        char *addr = strtok(input, "/");
        char *cidr = strtok(NULL, "/");

        if (addr == NULL || cidr == NULL) {
            printf("Invalid input format. Use <address>/<CIDR>\n");
            continue;
        }

        if (atoi(cidr) < 0 || atoi(cidr) > 32) {
            printf("CIDR must be between 0 and 32.\n");
            continue;
        }

        strcpy(subnets[subnet_count].addr, addr);
        strcpy(subnets[subnet_count].cidr, cidr);

        calculate_mask(cidr, subnets[subnet_count].mask);
        calculate_broadcast(addr, subnets[subnet_count].mask, subnets[subnet_count].broadcast);
        subnets[subnet_count].hosts = calculate_hosts(cidr);

        display_subnet(&subnets[subnet_count]);

        subnet_count++;
    }

    printf("Thank you for using the Subnet Calculator!\n");
    return 0;
}