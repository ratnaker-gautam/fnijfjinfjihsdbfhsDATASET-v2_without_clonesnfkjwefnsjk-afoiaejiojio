//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80
#define MAX_IP_LENGTH 16
#define MAX_PORT_LENGTH 6

typedef struct {
    char ip[MAX_IP_LENGTH];
    char port[MAX_PORT_LENGTH];
    int action;
} rule_t;

int main() {
    int num_rules = 0;
    rule_t rules[MAX_RULES];

    while (num_rules < MAX_RULES) {
        printf("Enter a rule (ip:port:allow/deny): ");
        char rule_str[MAX_RULE_LENGTH];
        fgets(rule_str, MAX_RULE_LENGTH, stdin);

        char *token = strtok(rule_str, ":");
        if (token == NULL) {
            printf("Invalid rule\n");
            continue;
        }

        strcpy(rules[num_rules].ip, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            printf("Invalid rule\n");
            continue;
        }

        strcpy(rules[num_rules].port, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            printf("Invalid rule\n");
            continue;
        }

        if (strcmp(token, "allow") == 0) {
            rules[num_rules].action = 1;
        } else if (strcmp(token, "deny") == 0) {
            rules[num_rules].action = 0;
        } else {
            printf("Invalid rule\n");
            continue;
        }

        num_rules++;
    }

    int num_allowed = 0;

    while (true) {
        char ip[MAX_IP_LENGTH];
        char port[MAX_PORT_LENGTH];

        printf("Enter an IP and port to check: ");
        fgets(ip, MAX_IP_LENGTH, stdin);
        fgets(port, MAX_PORT_LENGTH, stdin);

        for (int i = 0; i < num_rules; i++) {
            if (strcmp(rules[i].ip, ip) == 0 && strcmp(rules[i].port, port) == 0) {
                if (rules[i].action == 1) {
                    printf("Allowed\n");
                    num_allowed++;
                    break;
                } else {
                    printf("Denied\n");
                    break;
                }
            }
        }

        if (num_allowed == num_rules) {
            printf("All rules have been checked\n");
            break;
        }
    }

    return 0;
}