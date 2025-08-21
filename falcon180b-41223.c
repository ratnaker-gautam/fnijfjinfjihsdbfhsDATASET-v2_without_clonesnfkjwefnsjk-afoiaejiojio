//Falcon-180B DATASET v1.0 Category: Firewall ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_LINE_LENGTH 1024
#define MAX_IP_LENGTH 16
#define MAX_PORT_LENGTH 6

typedef struct {
    char ip[MAX_IP_LENGTH];
    char port[MAX_PORT_LENGTH];
    int action;
} Rule;

int main() {
    FILE *rules_file;
    char line[MAX_LINE_LENGTH];
    char *token;
    Rule rules[MAX_RULES];
    int num_rules = 0;

    rules_file = fopen("firewall_rules.txt", "r");

    if (rules_file == NULL) {
        printf("Error: Could not open firewall rules file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, rules_file)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "allow") == 0) {
            rules[num_rules].action = 1;
        } else if (strcmp(token, "deny") == 0) {
            rules[num_rules].action = 0;
        } else {
            printf("Error: Invalid rule action.\n");
            return 1;
        }

        token = strtok(NULL, " \t\n\r\f\v");
        if (token == NULL) {
            printf("Error: Invalid rule.\n");
            return 1;
        }

        strcpy(rules[num_rules].ip, token);
        strcpy(rules[num_rules].port, "*");
        num_rules++;

        if (num_rules >= MAX_RULES) {
            printf("Error: Maximum number of rules reached.\n");
            return 1;
        }
    }

    fclose(rules_file);

    printf("Firewall rules loaded:\n");
    for (int i = 0; i < num_rules; i++) {
        printf("Rule %d: %s %s -> %s\n", i, rules[i].action == 1? "allow" : "deny", rules[i].ip, rules[i].port);
    }

    return 0;
}