//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Sherlock's Firewall Rules
typedef struct {
    char *source_ip;
    char *destination_ip;
    int source_port;
    int destination_port;
    char *protocol;
    bool allow;
} FirewallRule;

// Watson's Packet Sniffer
typedef struct {
    char *source_ip;
    char *destination_ip;
    int source_port;
    int destination_port;
    char *protocol;
} Packet;

// Moriarty's Firewall
FirewallRule rules[100];
int num_rules = 0;

void AddRule(char *source_ip, char *destination_ip, int source_port,
             int destination_port, char *protocol, bool allow) {
    rules[num_rules].source_ip = source_ip;
    rules[num_rules].destination_ip = destination_ip;
    rules[num_rules].source_port = source_port;
    rules[num_rules].destination_port = destination_port;
    rules[num_rules].protocol = protocol;
    rules[num_rules].allow = allow;
    num_rules++;
}

bool CheckRule(Packet *packet) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(packet->source_ip, rules[i].source_ip) == 0 &&
            strcmp(packet->destination_ip, rules[i].destination_ip) == 0 &&
            packet->source_port == rules[i].source_port &&
            packet->destination_port == rules[i].destination_port &&
            strcmp(packet->protocol, rules[i].protocol) == 0) {
            return rules[i].allow;
        }
    }
    return false;
}

int main() {
    // Elementary, my dear Watson
    AddRule("192.168.1.1", "192.168.1.10", 80, 80, "TCP", true);
    AddRule("192.168.1.10", "192.168.1.1", 443, 443, "TCP", true);
    AddRule("192.168.1.1", "192.168.1.10", 22, 22, "TCP", true);
    AddRule("192.168.1.10", "192.168.1.1", 21, 21, "TCP", true);
    AddRule("192.168.1.1", "192.168.1.10", 110, 110, "TCP", true);
    AddRule("192.168.1.10", "192.168.1.1", 143, 143, "TCP", true);

    Packet packet1 = {"192.168.1.1", "192.168.1.10", 80, 80, "TCP"};
    Packet packet2 = {"192.168.1.10", "192.168.1.1", 443, 443, "TCP"};
    Packet packet3 = {"192.168.1.1", "192.168.1.10", 22, 22, "TCP"};
    Packet packet4 = {"192.168.1.10", "192.168.1.1", 21, 21, "TCP"};
    Packet packet5 = {"192.168.1.1", "192.168.1.10", 110, 110, "TCP"};
    Packet packet6 = {"192.168.1.10", "192.168.1.1", 143, 143, "TCP"};
    Packet packet7 = {"192.168.1.1", "192.168.1.10", 53, 53, "UDP"};

    // The game is afoot!
    printf("Packet 1: %s\n", CheckRule(&packet1) ? "Allowed" : "Blocked");
    printf("Packet 2: %s\n", CheckRule(&packet2) ? "Allowed" : "Blocked");
    printf("Packet 3: %s\n", CheckRule(&packet3) ? "Allowed" : "Blocked");
    printf("Packet 4: %s\n", CheckRule(&packet4) ? "Allowed" : "Blocked");
    printf("Packet 5: %s\n", CheckRule(&packet5) ? "Allowed" : "Blocked");
    printf("Packet 6: %s\n", CheckRule(&packet6) ? "Allowed" : "Blocked");
    printf("Packet 7: %s\n", CheckRule(&packet7) ? "Allowed" : "Blocked");

    return 0;
}