//Falcon-180B DATASET v1.0 Category: Firewall ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RULE_COUNT 100
#define MAX_RULE_LENGTH 100
#define MAX_IP_LENGTH 16

typedef struct {
    char protocol[MAX_IP_LENGTH];
    char source_ip[MAX_IP_LENGTH];
    char dest_ip[MAX_IP_LENGTH];
    char action;
} rule;

void add_rule(rule *rules, int count, char *rule_str) {
    if (count >= MAX_RULE_COUNT) {
        printf("Error: Maximum rule count exceeded.\n");
        return;
    }

    strcpy(rules[count].protocol, "tcp");
    strcpy(rules[count].source_ip, "192.168.1.0/24");
    strcpy(rules[count].dest_ip, "10.0.0.0/8");

    if (rule_str[0] == 'A') {
        rules[count].action = 'A';
    } else if (rule_str[0] == 'D') {
        rules[count].action = 'D';
    } else {
        printf("Error: Invalid rule action.\n");
        return;
    }

    count++;
}

void print_rules(rule *rules, int count) {
    for (int i = 0; i < count; i++) {
        printf("Rule %d: %s %s %s %c\n", i + 1, rules[i].protocol, rules[i].source_ip, rules[i].dest_ip, rules[i].action);
    }
}

int main() {
    rule rules[MAX_RULE_COUNT];
    int rule_count = 0;

    add_rule(rules, rule_count, "A 192.168.1.0/24 10.0.0.0/8");
    add_rule(rules, rule_count, "D 10.0.0.0/8 192.168.1.0/24");

    print_rules(rules, rule_count);

    return 0;
}