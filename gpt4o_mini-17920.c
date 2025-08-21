//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IP_LENGTH 16
#define MAX_MASK_LENGTH 3

void splitIP(char *ip_str, int *ip) {
    char *token = strtok(ip_str, ".");
    int index = 0;
    while (token != NULL && index < 4) {
        ip[index++] = atoi(token);
        token = strtok(NULL, ".");
    }
}

void calculateSubnet(int *ip, int mask, int *subnet) {
    for (int i = 0; i < 4; i++) {
        if (i < (mask / 8)) {
            subnet[i] = ip[i];
        } else {
            subnet[i] = 0;
        }
    }

    // Handle remaining bits for the last octet
    if (mask % 8 != 0) {
        subnet[mask / 8] &= (255 << (8 - mask % 8));
    }
}

void calculateBroadcast(int *subnet, int mask, int *broadcast) {
    for (int i = 0; i < 4; i++) {
        if (i < (mask / 8)) {
            broadcast[i] = subnet[i];
        } else {
            broadcast[i] = 255; 
        }
    }

    // Handle remaining bits for the last octet
    if (mask % 8 != 0) {
        broadcast[mask / 8] |= (255 >> (8 - mask % 8));
    }
}

void displayResults(int *subnet, int *broadcast) {
    printf("\n🎉 Awesome! Here are your subnet details: 🎉\n");
    printf("💻 Subnet Address: %d.%d.%d.%d\n", subnet[0], subnet[1], subnet[2], subnet[3]);
    printf("📡 Broadcast Address: %d.%d.%d.%d\n", broadcast[0], broadcast[1], broadcast[2], broadcast[3]);
}

int main() {
    char ip_str[MAX_IP_LENGTH];
    char mask_str[MAX_MASK_LENGTH];
    int ip[4], subnet[4], broadcast[4];
    int mask;

    printf("🌟 Welcome to the Happy Subnet Calculator! 🌟\n\n");
    printf("Please enter an IP address (e.g., 192.168.1.1): ");
    fgets(ip_str, sizeof(ip_str), stdin);
    ip_str[strcspn(ip_str, "\n")] = 0; // remove newline character

    printf("Please enter a subnet mask in CIDR format (e.g., 24): ");
    fgets(mask_str, sizeof(mask_str), stdin);
    mask = atoi(mask_str);

    // Input Validation
    if (mask < 0 || mask > 32) {
        printf("😢 Oops! The subnet mask should be between 0 and 32. Please try again!\n");
        return 1;
    }

    // Split the IP address
    splitIP(ip_str, ip);

    // Calculate Subnet and Broadcast addresses
    calculateSubnet(ip, mask, subnet);
    calculateBroadcast(subnet, mask, broadcast);

    // Display the results 🥳
    displayResults(subnet, broadcast);

    printf("\nThank you for using the Happy Subnet Calculator! 😊\n");
    return 0;
}