//Falcon-180B DATASET v1.0 Category: Firewall ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char source_ip[16];
    char dest_ip[16];
    char protocol[10];
    int source_port;
    int dest_port;
    int action; // 0 = allow, 1 = deny
} rule_t;

int num_rules = 0;
rule_t rules[MAX_RULES];

void add_rule(char* source_ip, char* dest_ip, char* protocol, int source_port, int dest_port, int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }

    strncpy(rules[num_rules].source_ip, source_ip, 16);
    strncpy(rules[num_rules].dest_ip, dest_ip, 16);
    strncpy(rules[num_rules].protocol, protocol, 10);
    rules[num_rules].source_port = source_port;
    rules[num_rules].dest_port = dest_port;
    rules[num_rules].action = action;

    num_rules++;
}

int match_rule(char* source_ip, int source_port, char* dest_ip, int dest_port, char* protocol) {
    for (int i = 0; i < num_rules; i++) {
        if ((strcmp(rules[i].source_ip, source_ip) == 0 || rules[i].source_ip[0] == '\0') &&
            (strcmp(rules[i].dest_ip, dest_ip) == 0 || rules[i].dest_ip[0] == '\0') &&
            (strcmp(rules[i].protocol, protocol) == 0 || rules[i].protocol[0] == '\0') &&
            ((rules[i].source_port == 0 || rules[i].source_port == source_port) &&
             (rules[i].dest_port == 0 || rules[i].dest_port == dest_port))) {
            return rules[i].action;
        }
    }

    return -1; // No matching rule found
}

int main() {
    add_rule("192.168.0.1", "192.168.0.2", "tcp", 80, 80, 0); // Allow HTTP traffic from 192.168.0.1 to 192.168.0.2
    add_rule("192.168.0.3", "192.168.0.4", "udp", 53, 53, 0); // Allow DNS traffic from 192.168.0.3 to 192.168.0.4
    add_rule("", "", "", 0, 0, 1); // Deny all other traffic

    char source_ip[16] = "192.168.0.5";
    int source_port = 1234;
    char dest_ip[16] = "192.168.0.6";
    int dest_port = 5678;
    char protocol[10] = "tcp";

    int action = match_rule(source_ip, source_port, dest_ip, dest_port, protocol);

    if (action == 0) {
        printf("Traffic allowed.\n");
    } else {
        printf("Traffic denied.\n");
    }

    return 0;
}