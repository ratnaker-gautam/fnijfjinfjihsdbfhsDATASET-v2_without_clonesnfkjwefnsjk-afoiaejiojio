//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_IP_LENGTH 16
#define MAX_MASK_LENGTH 3
#define MAX_SUBNET_LENGTH 16

// Function to convert IP string to a uint32_t
uint32_t ip_to_int(const char *ip) {
    uint32_t result = 0;
    uint8_t octet;
    char *token, *end;
    char ip_copy[MAX_IP_LENGTH];
    
    strncpy(ip_copy, ip, MAX_IP_LENGTH);
    
    token = strtok(ip_copy, ".");
    while (token != NULL) {
        octet = (uint8_t)strtol(token, &end, 10);
        if (*end != '\0' || octet > 255) {
            fprintf(stderr, "Invalid IP format!\n");
            exit(EXIT_FAILURE);
        }
        result = (result << 8) | octet;
        token = strtok(NULL, ".");
    }
    
    return result;
}

// Function to convert uint32_t back to IP string
void int_to_ip(uint32_t ip, char *result) {
    sprintf(result, "%u.%u.%u.%u", (ip >> 24) & 0xFF, (ip >> 16) & 0xFF, 
                                    (ip >> 8) & 0xFF, ip & 0xFF);
}

// Function to calculate the subnet
void calculate_subnet(const char *ip_str, const char *mask_str, char *subnet, char *broadcast) {
    uint32_t ip = ip_to_int(ip_str);
    uint32_t mask = ip_to_int(mask_str);
    uint32_t subnet_int = ip & mask;
    uint32_t broadcast_int = subnet_int | ~mask;

    int_to_ip(subnet_int, subnet);
    int_to_ip(broadcast_int, broadcast);
}

// Function to validate input
int validate_input(const char *ip, const char *mask) {
    int dot_count_ip = 0, dot_count_mask = 0;

    for (int i = 0; ip[i] != '\0'; i++) {
        if (ip[i] == '.') dot_count_ip++;
    }
    for (int i = 0; mask[i] != '\0'; i++) {
        if (mask[i] == '.') dot_count_mask++;
    }

    return (dot_count_ip == 3 && dot_count_mask == 3);
}

int main() {
    char ip[MAX_IP_LENGTH];
    char mask[MAX_MASK_LENGTH];
    char subnet[MAX_SUBNET_LENGTH];
    char broadcast[MAX_SUBNET_LENGTH];

    printf("Welcome to the Subnet Calculator!\n");
    
    printf("Enter the IP address: ");
    fgets(ip, sizeof(ip), stdin);
    ip[strcspn(ip, "\n")] = 0; // Remove newline character

    printf("Enter the Subnet Mask: ");
    fgets(mask, sizeof(mask), stdin);
    mask[strcspn(mask, "\n")] = 0; // Remove newline character

    if (!validate_input(ip, mask)) {
        fprintf(stderr, "Invalid IP or Mask format!\n");
        return EXIT_FAILURE;
    }

    calculate_subnet(ip, mask, subnet, broadcast);

    printf("\nSubnet: %s\n", subnet);
    printf("Broadcast: %s\n", broadcast);

    return EXIT_SUCCESS;
}