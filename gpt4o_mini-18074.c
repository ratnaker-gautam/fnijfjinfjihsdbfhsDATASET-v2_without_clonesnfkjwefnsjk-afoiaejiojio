//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define IP_LEN 16
#define PORT_LEN 6

typedef struct {
    char ip[IP_LEN];
    int port;
    int is_allowed; // 1 for allowed, 0 for blocked
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

// Function to add a rule to the firewall
void add_rule(const char* ip, int port, int is_allowed) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].ip, ip, IP_LEN);
        rules[rule_count].port = port;
        rules[rule_count].is_allowed = is_allowed;
        rule_count++;
        printf("Rule added: %s:%d is %s\n", ip, port, is_allowed ? "allowed" : "blocked");
    } else {
        printf("Maximum rule limit reached!\n");
    }
}

// Function to check if an incoming connection is allowed
int check_rule(const char* ip, int port) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0 && rules[i].port == port) {
            return rules[i].is_allowed;
        }
    }
    // If no rule matches, deny the connection by default
    return 0; 
}

// Function to display current firewall rules
void display_rules() {
    printf("Current Firewall Rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("Rule #%d: %s:%d is %s\n", i + 1, rules[i].ip, rules[i].port, 
               rules[i].is_allowed ? "allowed" : "blocked");
    }
}

// Function to simulate incoming connections
void simulate_connections() {
    // Example incoming connections
    const char* test_ips[] = {"192.168.1.10", "192.168.1.20", "10.0.0.5", "172.16.0.1"};
    int test_ports[] = {8080, 80, 443, 22};

    for (int i = 0; i < 4; i++) {
        const char* ip = test_ips[i];
        int port = test_ports[i];
        int allowed = check_rule(ip, port);
        printf("Incoming connection from %s:%d is %s\n", ip, port, allowed ? "allowed" : "blocked");
    }
}

int main() {
    // Adding some example rules
    add_rule("192.168.1.10", 8080, 1); // Allow
    add_rule("192.168.1.20", 80, 0);   // Block
    add_rule("10.0.0.5", 443, 1);       // Allow
    add_rule("172.16.0.1", 22, 0);      // Block
    
    // Display current rules
    display_rules();

    // Simulating connections
    simulate_connections();

    return 0;
}