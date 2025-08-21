//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char *pattern;
    int action;
} Rule;

typedef struct {
    Rule rules[MAX_RULES];
    int num_rules;
    char log[MAX_LOG_ENTRIES][1024];
    int num_log_entries;
} IDS;

void init_ids(IDS *ids) {
    ids->num_rules = 0;
    ids->num_log_entries = 0;
}

int add_rule(IDS *ids, char *pattern, int action) {
    if (ids->num_rules >= MAX_RULES) {
        return -1;
    }
    Rule rule = {.pattern = strdup(pattern),.action = action};
    ids->rules[ids->num_rules++] = rule;
    return 0;
}

int log_entry(IDS *ids, char *msg) {
    if (ids->num_log_entries >= MAX_LOG_ENTRIES) {
        return -1;
    }
    strcpy(ids->log[ids->num_log_entries++], msg);
    return 0;
}

int match_rule(IDS *ids, char *data) {
    for (int i = 0; i < ids->num_rules; i++) {
        if (strstr(data, ids->rules[i].pattern)) {
            if (ids->rules[i].action == 1) {
                log_entry(ids, "Possible intrusion detected!");
            }
            return 1;
        }
    }
    return 0;
}

int main() {
    IDS ids;
    init_ids(&ids);

    add_rule(&ids, "admin", 1);
    add_rule(&ids, "root", 1);

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        if (match_rule(&ids, buffer)) {
            printf("Intrusion detected!\n");
        }
    }

    return 0;
}