//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: recursive
#include <stdio.h>
#include <string.h>

#define BLOCKLIST_SIZE 5
#define IP_SIZE 16

// Predefined blocklist of IP addresses
const char *blocklist[BLOCKLIST_SIZE] = {
    "192.168.1.1",
    "10.0.0.1",
    "172.16.0.1",
    "203.0.113.5",
    "198.51.100.2"
};

// Function to check if an IP address is blocked
int isBlocked(const char *ip, int index) {
    if (index < 0) {
        return 0; // IP is not blocked
    }
    
    if (strcmp(ip, blocklist[index]) == 0) {
        return 1; // IP is blocked
    }
    
    // Recursively check previous index
    return isBlocked(ip, index - 1);
}

// Function to process and check multiple IP addresses
void checkIPs(const char **ips, int count, int current) {
    if (current >= count) {
        return; // Base case: all IPs checked
    }
    
    if (isBlocked(ips[current], BLOCKLIST_SIZE - 1)) {
        printf("Access Denied: %s is blocked by the firewall.\n", ips[current]);
    } else {
        printf("Access Granted: %s is allowed through the firewall.\n", ips[current]);
    }

    // Recursive call for the next IP address
    checkIPs(ips, count, current + 1);
}

int main() {
    const char *ipsToCheck[] = {
        "192.168.1.1",
        "192.168.1.2",
        "10.0.0.1",
        "172.16.0.2",
        "203.0.113.5",
        "77.88.99.100",
        "198.51.100.2",
        "203.0.113.10"
    };

    int count = sizeof(ipsToCheck) / sizeof(ipsToCheck[0]);
    
    printf("Checking IP addresses against the firewall:\n");
    checkIPs(ipsToCheck, count, 0);

    return 0;
}