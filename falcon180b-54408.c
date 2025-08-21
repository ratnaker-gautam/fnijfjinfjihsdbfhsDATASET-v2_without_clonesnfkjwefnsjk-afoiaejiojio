//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char *pattern;
    char *action;
} Rule;

typedef struct {
    Rule rules[MAX_RULES];
    int num_rules;
    char log[MAX_LOG_ENTRIES][256];
    int num_log_entries;
} IDS;

void init_ids(IDS *ids) {
    ids->num_rules = 0;
    ids->num_log_entries = 0;
}

int add_rule(IDS *ids, char *pattern, char *action) {
    if (ids->num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return -1;
    }

    Rule rule;
    strcpy(rule.pattern, pattern);
    strcpy(rule.action, action);

    ids->rules[ids->num_rules] = rule;
    ids->num_rules++;

    return 0;
}

int match_rule(IDS *ids, char *input) {
    for (int i = 0; i < ids->num_rules; i++) {
        Rule rule = ids->rules[i];
        if (strcmp(rule.pattern, input) == 0) {
            printf("Matched rule %d: %s\n", i, rule.action);
            return i;
        }
    }

    return -1;
}

void log_event(IDS *ids, char *event) {
    if (ids->num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Maximum number of log entries reached.\n");
        return;
    }

    strcpy(ids->log[ids->num_log_entries], event);
    ids->num_log_entries++;
}

int main() {
    IDS ids;
    init_ids(&ids);

    add_rule(&ids, "admin", "ALERT: Possible admin access");
    add_rule(&ids, "root", "ALERT: Possible root access");

    char input[256];
    while (fgets(input, 256, stdin)!= NULL) {
        int matched_rule = match_rule(&ids, input);
        if (matched_rule!= -1) {
            char action[256];
            sprintf(action, "Rule %d matched: %s", matched_rule, ids.rules[matched_rule].action);
            log_event(&ids, action);
        }
    }

    return 0;
}