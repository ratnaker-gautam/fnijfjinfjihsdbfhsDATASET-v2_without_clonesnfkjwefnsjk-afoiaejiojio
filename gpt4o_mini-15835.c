//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define IP_SIZE 16

typedef enum { ALLOW, DENY } Action;

typedef struct {
    char ip[IP_SIZE];
    Action action;
} FirewallRule;

typedef struct {
    FirewallRule rules[MAX_RULES];
    int rule_count;
} Firewall;

void init_firewall(Firewall *fw) {
    fw->rule_count = 0;
}

int add_rule(Firewall *fw, const char *ip, Action action) {
    if (fw->rule_count >= MAX_RULES) {
        return -1; // Firewall rule limit reached
    }
    
    strcpy(fw->rules[fw->rule_count].ip, ip);
    fw->rules[fw->rule_count].action = action;
    fw->rule_count++;
    
    return 0; // Success
}

void view_rules(Firewall *fw) {
    printf("Firewall Rules:\n");
    for (int i = 0; i < fw->rule_count; i++) {
        printf("IP: %s => Action: %s\n",
               fw->rules[i].ip,
               fw->rules[i].action == ALLOW ? "ALLOW" : "DENY");
    }
}

Action check_ip(Firewall *fw, const char *ip) {
    for (int i = 0; i < fw->rule_count; i++) {
        if (strcmp(fw->rules[i].ip, ip) == 0) {
            return fw->rules[i].action;
        }
    }
    return ALLOW; // Default action is to allow if not specified
}

void simulate_connection(Firewall *fw, const char *ip) {
    Action action = check_ip(fw, ip);
    if (action == ALLOW) {
        printf("Connection from IP %s is ALLOWED.\n", ip);
    } else {
        printf("Connection from IP %s is DENIED.\n", ip);
    }
}

int main() {
    Firewall fw;
    init_firewall(&fw);
    
    // Sample rules (for demonstration)
    add_rule(&fw, "192.168.1.10", ALLOW);
    add_rule(&fw, "192.168.1.20", DENY);
    add_rule(&fw, "10.0.0.5", ALLOW);
    
    // View current rules
    view_rules(&fw);
    
    // Simulate incoming connections
    char connections[][IP_SIZE] = {"192.168.1.10", "192.168.1.20", 
                                     "10.0.0.5", "192.168.1.30"};
    
    printf("\nSimulating Connection Attempts:\n");
    for (int i = 0; i < 4; i++) {
        simulate_connection(&fw, connections[i]);
    }
    
    // Add a new rule
    char new_ip[] = "192.168.1.30";
    printf("\nAdding new rule: %s DENY\n", new_ip);
    add_rule(&fw, new_ip, DENY);
    
    // View updated rules
    view_rules(&fw);
    
    // Simulate incoming connections again
    printf("\nSimulating Connection Attempts:\n");
    for (int i = 0; i < 4; i++) {
        simulate_connection(&fw, connections[i]);
    }

    return 0;
}