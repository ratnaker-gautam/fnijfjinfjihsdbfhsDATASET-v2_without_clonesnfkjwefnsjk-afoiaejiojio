//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char *pattern;
    int action;
} Rule;

typedef struct {
    Rule rules[MAX_RULES];
    int num_rules;
    char log[MAX_LOG_ENTRIES][256];
    int num_log_entries;
} IDS;

void IDS_Init(IDS *ids) {
    ids->num_rules = 0;
    ids->num_log_entries = 0;
}

int IDS_AddRule(IDS *ids, char *pattern, int action) {
    if (ids->num_rules >= MAX_RULES) {
        return -1;
    }

    ids->rules[ids->num_rules].pattern = strdup(pattern);
    ids->rules[ids->num_rules].action = action;

    ids->num_rules++;

    return 0;
}

int IDS_Log(IDS *ids, char *message) {
    if (ids->num_log_entries >= MAX_LOG_ENTRIES) {
        return -1;
    }

    strcpy(ids->log[ids->num_log_entries], message);
    ids->num_log_entries++;

    return 0;
}

int IDS_Match(IDS *ids, char *data) {
    int i;

    for (i = 0; i < ids->num_rules; i++) {
        if (strstr(data, ids->rules[i].pattern)!= NULL) {
            switch (ids->rules[i].action) {
                case 1:
                    IDS_Log(ids, "ALERT: Possible intrusion detected!");
                    break;
                case 2:
                    IDS_Log(ids, "WARNING: Suspicious activity detected.");
                    break;
                case 3:
                    IDS_Log(ids, "INFO: System activity logged.");
                    break;
            }

            return 1;
        }
    }

    return 0;
}

int main() {
    IDS ids;
    IDS_Init(&ids);

    IDS_AddRule(&ids, "admin", 1);
    IDS_AddRule(&ids, "root", 1);
    IDS_AddRule(&ids, "password", 1);

    char data[] = "The admin changed the root password.";

    if (IDS_Match(&ids, data)) {
        printf("Anomaly detected in the following message:\n%s\n", data);
    }

    return 0;
}