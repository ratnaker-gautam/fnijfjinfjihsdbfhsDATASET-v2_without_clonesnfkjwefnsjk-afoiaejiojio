//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Let's define a maximum number of blocked IP addresses
#define MAX_BLOCKED_IPS 10
#define MAX_IP_LENGTH 16

// A struct to hold blocked IP addresses
typedef struct {
    char blockedIPs[MAX_BLOCKED_IPS][MAX_IP_LENGTH];
    int count;
} Firewall;

// Function to initialize the firewall
void initializeFirewall(Firewall *fw) {
    fw->count = 0;
    printf("🎉 Firewall initialized! Ready to block unwanted packets! 🎉\n");
}

// Function to add an IP address to the block list
void blockIP(Firewall *fw, const char *ip) {
    if (fw->count < MAX_BLOCKED_IPS) {
        strncpy(fw->blockedIPs[fw->count], ip, MAX_IP_LENGTH);
        fw->blockedIPs[fw->count][MAX_IP_LENGTH - 1] = '\0'; // Null-terminate for safety
        fw->count++;
        printf("🚫 Blocked IP address: %s 🚫\n", ip);
    } else {
        printf("🔥 Max limit reached! Can't block more IPs! 🔥\n");
    }
}

// Function to simulate packet arrival
void incomingPacket(const char *sourceIP, Firewall *fw) {
    printf("📡 Incoming packet from IP: %s\n", sourceIP);
    
    // Check if the source IP is blocked
    for (int i = 0; i < fw->count; i++) {
        if (strcmp(sourceIP, fw->blockedIPs[i]) == 0) {
            printf("❌ Packet from %s is BLOCKED! ❌\n", sourceIP);
            return;
        }
    }
    
    // If not blocked, let it through
    printf("🌟 Packet from %s is ALLOWED! 🌟\n", sourceIP);
}

// Function to display all blocked IPs
void displayBlockedIPs(Firewall *fw) {
    printf("🔒 Blocked IP addresses list:\n");
    for (int i = 0; i < fw->count; i++) {
        printf("- %s\n", fw->blockedIPs[i]);
    }
}

// Main function to run the firewall program
int main() {
    Firewall fw;
    initializeFirewall(&fw);

    // Example blocked IPs
    blockIP(&fw, "192.168.1.5");
    blockIP(&fw, "10.0.0.2");

    // Simulating incoming packets
    incomingPacket("192.168.1.10", &fw);
    incomingPacket("192.168.1.5", &fw);
    incomingPacket("10.0.0.2", &fw);
    incomingPacket("172.16.0.1", &fw);
    
    // Display the blocked IPs
    displayBlockedIPs(&fw);

    printf("🔥 Firewall simulation complete! Stay safe! 🔥\n");
    return 0;
}