//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 1000
#define MAX_RULE_LENGTH 100

typedef struct {
    char *rule;
    int action;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *rule, int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules exceeded.\n");
        return;
    }
    rules[num_rules].rule = strdup(rule);
    rules[num_rules].action = action;
    num_rules++;
}

int match_rule(char *input) {
    int i;
    for (i = 0; i < num_rules; i++) {
        if (strcmp(input, rules[i].rule) == 0) {
            return rules[i].action;
        }
    }
    return 0;
}

int main() {
    char input[MAX_RULE_LENGTH];
    int action;
    while (1) {
        printf("Enter a rule (e.g. \"allow 192.168.0.1\") or type \"exit\" to quit:\n");
        fgets(input, MAX_RULE_LENGTH, stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        }
        action = match_rule(input);
        if (action == 0) {
            printf("Invalid rule.\n");
        } else {
            printf("Action: %s\n", action == 1? "allow" : "deny");
        }
    }
    return 0;
}