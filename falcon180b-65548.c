//Falcon-180B DATASET v1.0 Category: Firewall ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_IP_LENGTH 16

typedef struct {
    char ip[MAX_IP_LENGTH];
    char action;
} rule;

int num_rules = 0;
rule rules[MAX_RULES];

void add_rule(char *ip, char action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }

    strcpy(rules[num_rules].ip, ip);
    rules[num_rules].action = action;
    num_rules++;
}

bool check_rule(char *ip) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(ip, rules[i].ip) == 0) {
            return rules[i].action == 'a';
        }
    }
    return false;
}

int main() {
    char input[MAX_RULE_LENGTH];

    printf("Firewall Configuration\n");
    printf("------------------------\n");

    while (true) {
        printf("Enter a rule (ip action): ");
        fgets(input, MAX_RULE_LENGTH, stdin);

        char *ip = strtok(input, " ");
        char action = tolower(strtok(NULL, " "));

        if (ip == NULL || action == '\0') {
            printf("Invalid rule format.\n");
            continue;
        }

        add_rule(ip, action);
    }

    printf("Firewall rules:\n");
    for (int i = 0; i < num_rules; i++) {
        printf("%s %c\n", rules[i].ip, rules[i].action);
    }

    while (true) {
        char ip[MAX_IP_LENGTH];
        printf("Enter an IP address to check: ");
        fgets(ip, MAX_IP_LENGTH, stdin);

        if (check_rule(ip)) {
            printf("Allowed.\n");
        } else {
            printf("Denied.\n");
        }
    }

    return 0;
}