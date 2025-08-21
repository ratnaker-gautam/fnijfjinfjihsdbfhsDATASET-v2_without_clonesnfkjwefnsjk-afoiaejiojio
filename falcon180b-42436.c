//Falcon-180B DATASET v1.0 Category: Firewall ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char action;
    char source_ip[16];
    char dest_ip[16];
    char protocol[10];
    int source_port;
    int dest_port;
} FirewallRule;

int num_rules = 0;
FirewallRule rules[MAX_RULES];

void add_rule(char action, char* source_ip, char* dest_ip, char* protocol, int source_port, int dest_port) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }
    rules[num_rules].action = action;
    strncpy(rules[num_rules].source_ip, source_ip, sizeof(rules[num_rules].source_ip));
    strncpy(rules[num_rules].dest_ip, dest_ip, sizeof(rules[num_rules].dest_ip));
    strncpy(rules[num_rules].protocol, protocol, sizeof(rules[num_rules].protocol));
    rules[num_rules].source_port = source_port;
    rules[num_rules].dest_port = dest_port;
    num_rules++;
}

int match_rule(char* source_ip, char* dest_ip, char* protocol, int source_port, int dest_port) {
    for (int i = 0; i < num_rules; i++) {
        if (rules[i].action!= 'A' && rules[i].action!= 'D') {
            continue;
        }
        if (strcmp(rules[i].source_ip, source_ip) == 0 &&
            strcmp(rules[i].dest_ip, dest_ip) == 0 &&
            strcmp(rules[i].protocol, protocol) == 0 &&
            rules[i].source_port == source_port &&
            rules[i].dest_port == dest_port) {
            return i;
        }
    }
    return -1;
}

int main() {
    add_rule('A', "192.168.1.2", "192.168.1.3", "TCP", 80, 80);
    add_rule('D', "192.168.1.2", "192.168.1.3", "TCP", 80, 80);

    int match_index = match_rule("192.168.1.2", "192.168.1.3", "TCP", 80, 80);
    if (match_index >= 0) {
        printf("Match found for rule %d\n", match_index);
    } else {
        printf("No match found\n");
    }

    return 0;
}