//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_LOG_ENTRIES 1000

typedef struct rule_t {
    char *pattern;
    int action;
} rule_t;

typedef struct log_entry_t {
    char *message;
    time_t timestamp;
} log_entry_t;

rule_t rules[MAX_RULES];
int num_rules = 0;
log_entry_t log[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void add_rule(char *pattern, int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }
    rules[num_rules].pattern = strdup(pattern);
    rules[num_rules].action = action;
    num_rules++;
}

void log_message(char *message) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Maximum number of log entries reached.\n");
        return;
    }
    log[num_log_entries].message = strdup(message);
    time_t now = time(NULL);
    log[num_log_entries].timestamp = now;
    num_log_entries++;
}

bool match_rule(char *message, int rule_index) {
    return strstr(message, rules[rule_index].pattern)!= NULL;
}

void handle_log_entries() {
    for (int i = 0; i < num_log_entries; i++) {
        for (int j = 0; j < num_rules; j++) {
            if (match_rule(log[i].message, j)) {
                switch (rules[j].action) {
                    case 1:
                        printf("Alert: Rule %d matched log entry %d\n", j, i);
                        break;
                    case 2:
                        printf("Warning: Rule %d matched log entry %d\n", j, i);
                        break;
                    case 3:
                        printf("Info: Rule %d matched log entry %d\n", j, i);
                        break;
                    default:
                        printf("Error: Invalid rule action.\n");
                }
            }
        }
    }
}

int main() {
    add_rule("error", 1);
    add_rule("warning", 2);
    add_rule("info", 3);

    log_message("Error: System crashed");
    log_message("Warning: Disk space low");
    log_message("Info: User logged in");

    handle_log_entries();

    return 0;
}