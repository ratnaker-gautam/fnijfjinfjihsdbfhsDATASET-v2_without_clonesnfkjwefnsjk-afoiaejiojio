//Falcon-180B DATASET v1.0 Category: Firewall ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char *rule;
    int action;
} rule_t;

void add_rule(rule_t *rules, int num_rules, char *rule) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Too many rules.\n");
        exit(1);
    }
    rules[num_rules].rule = strdup(rule);
    rules[num_rules].action = 0;
    num_rules++;
}

int match_rule(rule_t *rules, int num_rules, char *input) {
    for (int i = 0; i < num_rules; i++) {
        if (strcasecmp(input, rules[i].rule) == 0) {
            return rules[i].action;
        }
    }
    return 0;
}

void print_rules(rule_t *rules, int num_rules) {
    printf("Rules:\n");
    for (int i = 0; i < num_rules; i++) {
        printf("%d: %s\n", i, rules[i].rule);
    }
}

int main() {
    rule_t rules[MAX_RULES];
    int num_rules = 0;

    add_rule(rules, num_rules, "ALLOW 192.168.0.1");
    add_rule(rules, num_rules, "DENY 192.168.0.2");
    add_rule(rules, num_rules, "ALLOW 192.168.0.3");
    add_rule(rules, num_rules, "DENY 192.168.0.4");

    print_rules(rules, num_rules);

    char input[MAX_RULE_LENGTH];
    while (fgets(input, MAX_RULE_LENGTH, stdin)!= NULL) {
        int action = match_rule(rules, num_rules, input);
        if (action == 1) {
            printf("ALLOW\n");
        } else if (action == 0) {
            printf("DENY\n");
        }
    }

    return 0;
}