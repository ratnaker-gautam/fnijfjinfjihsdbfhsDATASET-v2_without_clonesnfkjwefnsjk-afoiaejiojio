//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void printBinary(unsigned char octet) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (octet >> i) & 1);
    }
}

void calculateSubnet(const char* ip_address, const char* subnet_mask) {
    struct sockaddr_in ip, mask, network, broadcast;

    // Convert IP and Subnet Mask to binary form
    inet_pton(AF_INET, ip_address, &(ip.sin_addr));
    inet_pton(AF_INET, subnet_mask, &(mask.sin_addr));

    // Calculate Network Address
    network.sin_addr.s_addr = ip.sin_addr.s_addr & mask.sin_addr.s_addr;

    // Calculate Broadcast Address
    broadcast.sin_addr.s_addr = network.sin_addr.s_addr | ~mask.sin_addr.s_addr;

    // Print the results
    printf("IP Address:       %s\n", ip_address);
    printf("Subnet Mask:      %s\n", subnet_mask);
    printf("Network Address:  %s\n", inet_ntoa(network.sin_addr));
    printf("Broadcast Address: %s\n", inet_ntoa(broadcast.sin_addr));

    // Print binary representation
    printf("\nBinary Representation:\n");
    printf("IP Address:       ");
    for (int i = 0; i < 4; i++) {
        printBinary(((uint8_t*)&ip.sin_addr)[i]);
        printf(i < 3 ? "." : "\n"); // Add dot between octets
    }

    printf("Subnet Mask:      ");
    for (int i = 0; i < 4; i++) {
        printBinary(((uint8_t*)&mask.sin_addr)[i]);
        printf(i < 3 ? "." : "\n"); // Add dot between octets
    }

    printf("Network Address:  ");
    for (int i = 0; i < 4; i++) {
        printBinary(((uint8_t*)&network.sin_addr)[i]);
        printf(i < 3 ? "." : "\n"); // Add dot between octets
    }

    printf("Broadcast Address: ");
    for (int i = 0; i < 4; i++) {
        printBinary(((uint8_t*)&broadcast.sin_addr)[i]);
        printf(i < 3 ? "." : "\n"); // Add dot between octets
    }

    printf("\nNetwork Size: %u hosts\n", ntohl(~mask.sin_addr.s_addr) + 1);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <IP Address> <Subnet Mask>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *ip_address = argv[1];
    const char *subnet_mask = argv[2];

    // Validate IP Address
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ip_address, &(sa.sin_addr));
    if (result <= 0) {
        printf("Invalid IP Address\n");
        return EXIT_FAILURE;
    }

    // Validate Subnet Mask
    result = inet_pton(AF_INET, subnet_mask, &(sa.sin_addr));
    if (result <= 0) {
        printf("Invalid Subnet Mask\n");
        return EXIT_FAILURE;
    }

    // Calculate and display the subnet information
    calculateSubnet(ip_address, subnet_mask);

    return EXIT_SUCCESS;
}