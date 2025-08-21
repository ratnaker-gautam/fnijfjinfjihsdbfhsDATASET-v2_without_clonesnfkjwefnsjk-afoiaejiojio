//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80
#define ALLOW 1
#define DENY 0

typedef struct {
    char rule[MAX_RULE_LENGTH];
    int action;
} Rule;

void add_rule(Rule rules[], int num_rules, char rule[], int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules exceeded.\n");
        exit(1);
    }

    strncpy(rules[num_rules].rule, rule, MAX_RULE_LENGTH);
    rules[num_rules].action = action;
    num_rules++;
}

int match_rule(Rule rules[], int num_rules, char packet[]) {
    for (int i = 0; i < num_rules; i++) {
        if (strstr(packet, rules[i].rule)!= NULL) {
            return rules[i].action;
        }
    }

    return DENY;
}

int main() {
    Rule rules[MAX_RULES];
    int num_rules = 0;

    add_rule(rules, num_rules, "Allow all traffic", ALLOW);
    add_rule(rules, num_rules, "Deny traffic from 192.168.1.1", DENY);
    add_rule(rules, num_rules, "Allow traffic to port 80", ALLOW);

    char packet[80];

    while (1) {
        printf("Enter a packet to be filtered (or type 'exit' to quit): ");
        scanf("%s", packet);

        if (strcmp(packet, "exit") == 0) {
            break;
        }

        int action = match_rule(rules, num_rules, packet);

        if (action == ALLOW) {
            printf("Packet allowed.\n");
        } else {
            printf("Packet denied.\n");
        }
    }

    return 0;
}