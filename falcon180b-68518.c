//Falcon-180B DATASET v1.0 Category: Firewall ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char ip[16];
    char action;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules;

void add_rule(char* ip, char action) {
    strcpy(rules[num_rules].ip, ip);
    rules[num_rules].action = action;
    num_rules++;
}

int main() {
    FILE* fp;
    char line[MAX_RULE_LENGTH];
    char* token;
    int i;

    fp = fopen("firewall.conf", "r");

    if (fp == NULL) {
        printf("Error: could not open firewall.conf\n");
        exit(1);
    }

    num_rules = 0;

    while (fgets(line, MAX_RULE_LENGTH, fp)!= NULL) {
        token = strtok(line, " \t\n");

        if (token == NULL) {
            continue;
        }

        if (strlen(token) == 0) {
            continue;
        }

        if (strcmp(token, "allow") == 0) {
            token = strtok(NULL, " \t\n");

            if (token == NULL) {
                continue;
            }

            add_rule(token, 'A');
        } else if (strcmp(token, "deny") == 0) {
            token = strtok(NULL, " \t\n");

            if (token == NULL) {
                continue;
            }

            add_rule(token, 'D');
        }
    }

    fclose(fp);

    for (i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].action, 'A') == 0) {
            printf("Allow: %s\n", rules[i].ip);
        } else if (strcmp(rules[i].action, 'D') == 0) {
            printf("Deny: %s\n", rules[i].ip);
        }
    }

    return 0;
}