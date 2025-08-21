//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_RULES 1000
#define MAX_RULE_LENGTH 80
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char rule[MAX_RULE_LENGTH];
    bool allowed;
} Rule;

typedef struct {
    Rule rules[MAX_RULES];
    int num_rules;
    char log[MAX_LOG_ENTRIES][200];
    int num_log_entries;
} Firewall;

void init_firewall(Firewall *fw) {
    fw->num_rules = 0;
    fw->num_log_entries = 0;
}

void add_rule(Firewall *fw, const char *rule, bool allowed) {
    if (fw->num_rules >= MAX_RULES) {
        printf("Error: Too many rules.\n");
        return;
    }

    strncpy(fw->rules[fw->num_rules].rule, rule, MAX_RULE_LENGTH);
    fw->rules[fw->num_rules].allowed = allowed;
    fw->num_rules++;
}

bool check_rule(Firewall *fw, const char *data) {
    int i;

    for (i = 0; i < fw->num_rules; i++) {
        if (strstr(data, fw->rules[i].rule)) {
            if (fw->rules[i].allowed) {
                return true;
            } else {
                log_entry(fw, "Denied", data);
                return false;
            }
        }
    }

    log_entry(fw, "Allowed", data);
    return true;
}

void log_entry(Firewall *fw, const char *action, const char *data) {
    if (fw->num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full.\n");
        return;
    }

    sprintf(fw->log[fw->num_log_entries], "%s: %s", action, data);
    fw->num_log_entries++;
}

void print_log(Firewall *fw) {
    int i;

    for (i = 0; i < fw->num_log_entries; i++) {
        printf("%s\n", fw->log[i]);
    }
}

int main(int argc, char **argv) {
    Firewall fw;
    init_firewall(&fw);

    add_rule(&fw, "*.exe", false);
    add_rule(&fw, "*.dll", false);
    add_rule(&fw, "*.bat", false);
    add_rule(&fw, "*.cmd", false);
    add_rule(&fw, "*.vbs", false);
    add_rule(&fw, "*.ps1", false);

    while (true) {
        char data[200];
        printf("Enter data to check: ");
        fgets(data, 200, stdin);

        if (check_rule(&fw, data)) {
            printf("Data allowed.\n");
        } else {
            printf("Data denied.\n");
        }
    }

    return 0;
}