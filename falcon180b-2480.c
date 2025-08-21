//Falcon-180B DATASET v1.0 Category: Firewall ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_IP_LENGTH 16
#define ALLOW 1
#define DENY 0
#define ERROR -1

typedef struct {
    char ip[MAX_IP_LENGTH];
    int action;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *ip, int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }

    strncpy(rules[num_rules].ip, ip, MAX_IP_LENGTH);
    rules[num_rules].action = action;
    num_rules++;
}

int is_allowed(char *ip) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].ip, ip) == 0 && rules[i].action == ALLOW) {
            return ALLOW;
        }
    }

    return DENY;
}

int main() {
    char input[MAX_RULE_LENGTH];
    char ip[MAX_IP_LENGTH];

    printf("Enter rules in the format 'allow|deny <IP address>'\n");

    while (fgets(input, MAX_RULE_LENGTH, stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "allow") == 0 || strcmp(token, "ALLOW") == 0) {
            strcpy(ip, strtok(NULL, " "));
            add_rule(ip, ALLOW);
        } else if (strcmp(token, "deny") == 0 || strcmp(token, "DENY") == 0) {
            strcpy(ip, strtok(NULL, " "));
            add_rule(ip, DENY);
        } else {
            printf("Invalid rule: %s\n", input);
        }
    }

    printf("Enter an IP address to check:\n");
    fgets(ip, MAX_IP_LENGTH, stdin);

    int result = is_allowed(ip);

    if (result == ALLOW) {
        printf("Allowed\n");
    } else {
        printf("Denied\n");
    }

    return 0;
}