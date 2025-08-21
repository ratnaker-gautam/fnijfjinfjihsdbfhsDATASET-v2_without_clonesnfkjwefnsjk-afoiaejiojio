//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX_RULES 10
#define MAX_IP_LENGTH 16 // e.g., "255.255.255.255"
#define MAX_PORT 65535

typedef struct {
    char source_ip[MAX_IP_LENGTH];
    char destination_ip[MAX_IP_LENGTH];
    int port;
    int action; // 1 for Allow, 0 for Block
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *source_ip, const char *dest_ip, int port, int action) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].source_ip, source_ip, MAX_IP_LENGTH);
        strncpy(rules[rule_count].destination_ip, dest_ip, MAX_IP_LENGTH);
        rules[rule_count].port = port;
        rules[rule_count].action = action;
        rule_count++;
    } else {
        printf("Error: Maximum number of rules reached.\n");
    }
}

int packet_matches_rule(const char *source_ip, const char *dest_ip, int port) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].source_ip, source_ip) == 0 &&
            strcmp(rules[i].destination_ip, dest_ip) == 0 &&
            rules[i].port == port) {
            return rules[i].action; // Return the action of the matching rule
        }
    }
    return 0; // Default action is to block
}

void process_packet(const char *source_ip, const char *dest_ip, int port) {
    int action = packet_matches_rule(source_ip, dest_ip, port);
    if (action == 1) {
        printf("Packet from %s to %s on port %d: Allowed\n", source_ip, dest_ip, port);
    } else {
        printf("Packet from %s to %s on port %d: Blocked\n", source_ip, dest_ip, port);
    }
}

void display_rules() {
    printf("Current Firewall Rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("Rule %d: %s -> %s : %d [%s]\n", i + 1,
               rules[i].source_ip,
               rules[i].destination_ip,
               rules[i].port,
               rules[i].action ? "ALLOW" : "BLOCK");
    }
}

int main() {
    // Add some example rules to the firewall
    add_rule("192.168.1.1", "192.168.1.100", 80, 1);  // Allow HTTP from 192.168.1.1 to 192.168.1.100
    add_rule("192.168.1.2", "192.168.1.100", 22, 0);  // Block SSH from 192.168.1.2 to 192.168.1.100
    add_rule("192.168.1.1", "192.168.1.50", 443, 1);  // Allow HTTPS from 192.168.1.1 to 192.168.1.50
    add_rule("10.0.0.1", "10.0.0.2", 53, 1);           // Allow DNS from 10.0.0.1 to 10.0.0.2
    add_rule("10.0.0.3", "10.0.0.4", 123, 0);          // Block NTP from 10.0.0.3 to 10.0.0.4

    // Display rules
    display_rules();

    // Process a few packets to see how the firewall reacts
    process_packet("192.168.1.1", "192.168.1.100", 80);  // Allowed
    process_packet("192.168.1.2", "192.168.1.100", 22);  // Blocked
    process_packet("192.168.1.1", "192.168.1.50", 443);  // Allowed
    process_packet("10.0.0.3", "10.0.0.4", 123);          // Blocked
    process_packet("10.0.0.1", "10.0.0.2", 53);           // Allowed

    return 0;
}