//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: Ken Thompson
/*
 * Intrusion Detection System (IDS)
 *
 * This program is an example of a simple intrusion detection system
 * that uses a set of rules to detect suspicious behavior.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_STRING 100

typedef struct {
    char *rule;
    int (*action)(char *);
} rule_t;

int check_rule(char *data, rule_t *rules, int num_rules) {
    for (int i = 0; i < num_rules; i++) {
        if (strstr(data, rules[i].rule) != NULL) {
            return rules[i].action(data);
        }
    }
    return 0;
}

int handle_rule1(char *data) {
    printf("Rule 1 triggered! Suspicious data detected: %s\n", data);
    return 1;
}

int handle_rule2(char *data) {
    printf("Rule 2 triggered! Suspicious data detected: %s\n", data);
    return 1;
}

int main() {
    rule_t rules[] = {
        {"password", handle_rule1},
        {"admin", handle_rule2},
    };

    int num_rules = sizeof(rules) / sizeof(rules[0]);

    char data[MAX_STRING];
    while (1) {
        printf("Enter some data: ");
        fgets(data, MAX_STRING, stdin);

        if (check_rule(data, rules, num_rules)) {
            printf("Intrusion detected!\n");
            break;
        }
    }

    return 0;
}