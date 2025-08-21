//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 10
#define IP_LENGTH 16

typedef struct FirewallRule {
    char allowedIP[IP_LENGTH];
} FirewallRule;

FirewallRule rules[MAX_RULES];
int ruleCount = 0;

void addRule(const char* ip) {
    if (ruleCount < MAX_RULES) {
        strncpy(rules[ruleCount++].allowedIP, ip, IP_LENGTH);
        printf("Added rule: %s\n", ip);
    } else {
        printf("Rule limit reached, cannot add more.\n");
    }
}

int checkPacket(const char* ip, int index) {
    if (index >= ruleCount) {
        return 0; // IP not found
    }
    if (strcmp(rules[index].allowedIP, ip) == 0) {
        return 1; // IP found
    }
    return checkPacket(ip, index + 1); // Recursive call
}

void processPacket(const char* ip) {
    if (checkPacket(ip, 0)) {
        printf("Packet from %s is allowed.\n", ip);
    } else {
        printf("Packet from %s is denied.\n", ip);
    }
}

void loadFirewallRules() {
    // Initial sample rules
    addRule("192.168.1.1");
    addRule("10.0.0.5");
    addRule("172.16.0.10");
}

void displayRules() {
    printf("Current Firewall Rules:\n");
    for (int i = 0; i < ruleCount; i++) {
        printf("%s\n", rules[i].allowedIP);
    }
}

int main() {
    loadFirewallRules();
    displayRules();
    
    // Simulation of incoming packets
    const char* incomingPackets[] = {
        "192.168.1.1",
        "10.0.0.2",
        "172.16.0.10",
        "192.168.1.5",
        "10.0.0.5",
        "255.255.255.255"
    };

    for (int i = 0; i < sizeof(incomingPackets) / sizeof(incomingPackets[0]); i++) {
        processPacket(incomingPackets[i]);
    }

    return 0;
}