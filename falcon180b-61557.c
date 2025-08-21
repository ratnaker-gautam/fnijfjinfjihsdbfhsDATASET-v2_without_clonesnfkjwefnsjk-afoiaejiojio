//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_IP_LENGTH 16

typedef struct {
    char action[MAX_RULE_LENGTH];
    char ip[MAX_IP_LENGTH];
} rule_t;

int num_rules = 0;
rule_t rules[MAX_RULES];

void add_rule(char* action, char* ip) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }

    strcpy(rules[num_rules].action, action);
    strcpy(rules[num_rules].ip, ip);

    num_rules++;
}

int match_rule(char* ip) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return rules[i].action[0];
        }
    }

    return 0;
}

int main() {
    printf("Welcome to the Sherlock Holmes Firewall!\n");
    printf("Please enter your rules in the following format:\n");
    printf("Action [allow/deny] IP\n");

    char input[MAX_RULE_LENGTH];
    while (fgets(input, MAX_RULE_LENGTH, stdin)!= NULL) {
        char* action = strtok(input, " ");
        char* ip = strtok(NULL, " ");

        if (action == NULL || ip == NULL) {
            printf("Error: Invalid rule format.\n");
            continue;
        }

        add_rule(action, ip);
    }

    char ip[MAX_IP_LENGTH];
    while (fgets(ip, MAX_IP_LENGTH, stdin)!= NULL) {
        int action = match_rule(ip);

        if (action == 0) {
            printf("Access denied.\n");
        } else if (action == 'a') {
            printf("Access allowed.\n");
        } else {
            printf("Error: Invalid action.\n");
        }
    }

    return 0;
}