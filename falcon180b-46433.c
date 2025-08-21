//Falcon-180B DATASET v1.0 Category: Firewall ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 200
#define MAX_ALLOWED_PORTS 100
#define MAX_ALLOWED_IPS 100

typedef struct {
    char rule[MAX_RULE_LENGTH];
    char allowed_ports[MAX_ALLOWED_PORTS];
    char allowed_ips[MAX_ALLOWED_IPS];
} firewall_rule;

void add_rule(firewall_rule *rules, int num_rules, char *rule) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }
    strcpy(rules[num_rules].rule, rule);
    rules[num_rules].allowed_ports[0] = '\0';
    rules[num_rules].allowed_ips[0] = '\0';
    num_rules++;
}

void add_allowed_port(firewall_rule *rules, int num_rules, char *port) {
    int i;
    for (i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].rule, "") == 0) {
            strcpy(rules[i].rule, "ALLOW");
            strcat(rules[i].allowed_ports, port);
            break;
        }
    }
}

void add_allowed_ip(firewall_rule *rules, int num_rules, char *ip) {
    int i;
    for (i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].rule, "") == 0) {
            strcpy(rules[i].rule, "ALLOW");
            strcat(rules[i].allowed_ips, ip);
            break;
        }
    }
}

void display_rules(firewall_rule *rules, int num_rules) {
    int i;
    for (i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].rule, "")!= 0) {
            printf("%s\n", rules[i].rule);
        }
    }
}

int main() {
    firewall_rule rules[MAX_RULES];
    int num_rules = 0;

    add_rule(rules, num_rules, "BLOCK ALL");

    add_allowed_port(rules, num_rules, "80");
    add_allowed_port(rules, num_rules, "443");

    add_allowed_ip(rules, num_rules, "192.168.0.1");

    display_rules(rules, num_rules);

    return 0;
}