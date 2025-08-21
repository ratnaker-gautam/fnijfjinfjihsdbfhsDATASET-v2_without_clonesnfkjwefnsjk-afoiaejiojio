//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

void calculateSubnet(char *ip, char *mask) {
    struct in_addr ip_addr, mask_addr, network_addr, broadcast_addr;
    
    // Convert strings to in_addr structs
    if (inet_pton(AF_INET, ip, &ip_addr) <= 0) {
        printf("😱 Oh no! Invalid IP Address! Please try again.\n");
        return;
    }
    
    if (inet_pton(AF_INET, mask, &mask_addr) <= 0) {
        printf("😱 Oh dear! Invalid Subnet Mask! Please check it out!\n");
        return;
    }

    // Calculate Network Address
    network_addr.s_addr = ip_addr.s_addr & mask_addr.s_addr;

    // Calculate Broadcast Address
    broadcast_addr.s_addr = network_addr.s_addr | ~mask_addr.s_addr;

    // Calculate number of valid hosts
    unsigned long num_hosts = ntohl(~mask_addr.s_addr) - 1;

    // Output the results in a dramatic flair
    printf("🌐 Please hold your breath... The results are on their way! 🌐\n");
    printf("Your IP Address: %s\n", inet_ntoa(ip_addr));
    printf("Your Subnet Mask: %s\n", inet_ntoa(mask_addr));
    printf("🚀 Network Address: %s\n", inet_ntoa(network_addr));
    printf("📡 Broadcast Address: %s\n", inet_ntoa(broadcast_addr));
    printf("🔒 Number of valid hosts in this subnet: %lu\n", num_hosts);

    printf("😲 Wow! Can you believe it? All of this from just two inputs!\n");
}

int main() {
    char ip[16];
    char mask[16];

    printf("🎉 Welcome to the Ultimate Subnet Calculator! 🎉\n");
    printf("Please enter an IP address (e.g., 192.168.1.1): ");
    scanf("%15s", ip);
    
    printf("Please enter a Subnet Mask (e.g., 255.255.255.0): ");
    scanf("%15s", mask);

    printf("🤔 Let me do some math...\n");
    calculateSubnet(ip, mask);

    printf("🧠 You did great! Remember, networking can be fun! To infinity and beyond! 🚀\n");
    
    return 0;
}