//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_RULES 100
#define BUFFER_SIZE 1024
#define IP_ADDRESS_LENGTH 16

typedef struct {
    char action[10]; // "allow" or "deny"
    char ip[IP_ADDRESS_LENGTH];
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void initializeFirewall() {
    printf("[Futuristic Firewall]: Initialization Complete.\n");
}

void addRule(const char *action, const char *ip) {
    if (rule_count < MAX_RULES) {
        strcpy(rules[rule_count].action, action);
        strcpy(rules[rule_count].ip, ip);
        rule_count++;
        printf("[Futuristic Firewall]: Rule added -> %s %s\n", action, ip);
    } else {
        printf("[Futuristic Firewall]: Rule limit reached. Cannot add more rules.\n");
    }
}

int checkRule(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return strcmp(rules[i].action, "allow") == 0 ? 1 : -1; // 1 for allow, -1 for deny
        }
    }
    return 0; // No specific rule found (default action: allow)
}

void simulatePacketReception(const char *ip) {
    printf("[Futuristic Firewall]: Packet received from %s\n", ip);
    int ruleResult = checkRule(ip);
    if (ruleResult == 1) {
        printf("[Futuristic Firewall]: Packet from %s ALLOWED through the firewall.\n", ip);
    } else if (ruleResult == -1) {
        printf("[Futuristic Firewall]: Packet from %s DENIED by the firewall.\n", ip);
    } else {
        printf("[Futuristic Firewall]: No specific rule for %s; Packet ALLOWED by default.\n", ip);
    }
}

void displayRules() {
    printf("[Futuristic Firewall]: Current Rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("  %s %s\n", rules[i].action, rules[i].ip);
    }
}

int main() {
    initializeFirewall();
    
    // Example rules
    addRule("deny", "192.168.1.100");
    addRule("allow", "192.168.1.50");
    
    displayRules();

    // Simulating incoming packets
    char *test_ips[] = {
        "192.168.1.50",
        "192.168.1.100",
        "192.168.1.200",
        "10.0.0.5"
    };

    for (int i = 0; i < sizeof(test_ips)/sizeof(test_ips[0]); i++) {
        simulatePacketReception(test_ips[i]);
        sleep(1); // Delay for better readability of output
    }
    
    printf("[Futuristic Firewall]: Firewall simulation completed.\n");
    return 0;
}