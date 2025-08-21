//Falcon-180B DATASET v1.0 Category: Firewall ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 10
#define MAX_RULE_LENGTH 80
#define MAX_IP_LENGTH 16

typedef struct {
    char action[MAX_RULE_LENGTH];
    char ip[MAX_IP_LENGTH];
    int port;
} rule_t;

int main() {
    int num_rules = 0;
    rule_t rules[MAX_RULES];

    char input[MAX_RULE_LENGTH];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (num_rules >= MAX_RULES) {
            printf("Error: Maximum number of rules reached.\n");
            return 1;
        }

        if (strlen(input) > MAX_RULE_LENGTH) {
            printf("Error: Rule length exceeds maximum limit.\n");
            return 1;
        }

        strcpy(rules[num_rules].action, input);
        num_rules++;
    }

    char ip[MAX_IP_LENGTH];
    int port;
    while (num_rules < MAX_RULES) {
        printf("Enter IP address and port for rule %d:\n", num_rules + 1);
        fscanf(stdin, "%s %d", ip, &port);

        if (strlen(ip) > MAX_IP_LENGTH) {
            printf("Error: IP address exceeds maximum limit.\n");
            return 1;
        }

        strcpy(rules[num_rules].ip, ip);
        rules[num_rules].port = port;
        num_rules++;
    }

    printf("Firewall rules:\n");
    for (int i = 0; i < num_rules; i++) {
        printf("Rule %d: %s\n", i + 1, rules[i].action);
        printf("IP address: %s\n", rules[i].ip);
        printf("Port: %d\n\n", rules[i].port);
    }

    return 0;
}