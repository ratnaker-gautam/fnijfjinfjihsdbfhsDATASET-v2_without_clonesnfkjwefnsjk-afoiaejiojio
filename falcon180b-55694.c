//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_OF_RULES 100

typedef struct {
    char *pattern;
    int action;
} Rule;

typedef struct {
    Rule rules[MAX_NUM_OF_RULES];
    int num_of_rules;
} RuleSet;

void init_ruleset(RuleSet *ruleset) {
    ruleset->num_of_rules = 0;
}

void add_rule(RuleSet *ruleset, char *pattern, int action) {
    if (ruleset->num_of_rules >= MAX_NUM_OF_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }

    Rule rule;
    rule.pattern = strdup(pattern);
    rule.action = action;

    ruleset->rules[ruleset->num_of_rules] = rule;
    ruleset->num_of_rules++;
}

int match_rule(RuleSet *ruleset, char *line) {
    for (int i = 0; i < ruleset->num_of_rules; i++) {
        Rule rule = ruleset->rules[i];
        if (strstr(line, rule.pattern)!= NULL) {
            return rule.action;
        }
    }

    return 0;
}

int main() {
    RuleSet ruleset;
    init_ruleset(&ruleset);

    add_rule(&ruleset, "attack", 1);
    add_rule(&ruleset, "hack", 1);
    add_rule(&ruleset, "virus", 1);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        int action = match_rule(&ruleset, line);
        if (action == 1) {
            printf("Intrusion detected!\n");
        }
    }

    return 0;
}