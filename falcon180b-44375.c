//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char *pattern;
    char *action;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *pattern, char *action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Too many rules\n");
        exit(1);
    }
    rules[num_rules].pattern = strdup(pattern);
    rules[num_rules].action = strdup(action);
    num_rules++;
}

int match_rule(char *input) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(input, rules[i].pattern) == 0) {
            printf("Rule %d matched: %s\n", i, rules[i].action);
            return i;
        }
    }
    return -1;
}

int main() {
    add_rule("attack", "Raise alarm");
    add_rule("intrusion", "Activate defense system");
    add_rule("breach", "Lockdown facility");

    char input[MAX_RULE_LENGTH];
    while (1) {
        printf("Enter a string to check against rules: ");
        scanf("%s", input);
        int matched_rule = match_rule(input);
        if (matched_rule == -1) {
            printf("No rule matched\n");
        }
    }

    return 0;
}