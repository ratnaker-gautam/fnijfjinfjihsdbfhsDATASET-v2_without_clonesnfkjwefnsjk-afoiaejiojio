//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char *pattern;
    int action;
} rule_t;

typedef struct {
    char *ip;
    char *date;
    char *url;
} log_entry_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

log_entry_t log[MAX_LOG_ENTRIES];
int num_logs = 0;

void add_rule(char *pattern, int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }

    rules[num_rules].pattern = strdup(pattern);
    rules[num_rules].action = action;

    num_rules++;
}

int match_rule(char *input) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(input, rules[i].pattern) == 0) {
            return rules[i].action;
        }
    }

    return 0;
}

void add_log(char *ip, char *date, char *url) {
    if (num_logs >= MAX_LOG_ENTRIES) {
        printf("Error: Maximum number of log entries reached.\n");
        return;
    }

    log[num_logs].ip = strdup(ip);
    log[num_logs].date = strdup(date);
    log[num_logs].url = strdup(url);

    num_logs++;
}

void analyze_logs() {
    for (int i = 0; i < num_logs; i++) {
        char *ip = log[i].ip;
        char *date = log[i].date;
        char *url = log[i].url;

        int action = match_rule(url);

        if (action > 0) {
            printf("Intrusion detected at %s from IP %s: %s\n", date, ip, url);
        }
    }
}

int main() {
    add_rule("admin", 1);
    add_rule("login", 1);

    add_log("192.168.1.1", "2022-01-01", "http://example.com/admin");
    add_log("192.168.1.1", "2022-01-01", "http://example.com/login");

    analyze_logs();

    return 0;
}