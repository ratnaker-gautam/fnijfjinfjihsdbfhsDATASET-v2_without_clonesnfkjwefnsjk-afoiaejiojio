//Falcon-180B DATASET v1.0 Category: Firewall ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

struct rule {
    char *protocol;
    char *source_ip;
    char *destination_ip;
    char *action;
};

void add_rule(struct rule *rules, int num_rules) {
    printf("Enter protocol (e.g. TCP, UDP): ");
    char protocol[MAX_RULE_LENGTH];
    scanf("%s", protocol);

    printf("Enter source IP address: ");
    char source_ip[MAX_RULE_LENGTH];
    scanf("%s", source_ip);

    printf("Enter destination IP address: ");
    char destination_ip[MAX_RULE_LENGTH];
    scanf("%s", destination_ip);

    printf("Enter action (e.g. allow, deny): ");
    char action[MAX_RULE_LENGTH];
    scanf("%s", action);

    strcpy(rules[num_rules].protocol, protocol);
    strcpy(rules[num_rules].source_ip, source_ip);
    strcpy(rules[num_rules].destination_ip, destination_ip);
    strcpy(rules[num_rules].action, action);

    printf("Rule added.\n");
}

void print_rules(struct rule *rules, int num_rules) {
    for (int i = 0; i < num_rules; i++) {
        printf("Rule %d:\n", i + 1);
        printf("Protocol: %s\n", rules[i].protocol);
        printf("Source IP: %s\n", rules[i].source_ip);
        printf("Destination IP: %s\n", rules[i].destination_ip);
        printf("Action: %s\n\n", rules[i].action);
    }
}

void main() {
    struct rule rules[MAX_RULES];
    int num_rules = 0;

    while (num_rules < MAX_RULES) {
        printf("Enter 1 to add a rule, 0 to exit: ");
        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            add_rule(rules, num_rules);
        } else if (choice!= 0) {
            printf("Invalid choice.\n");
        } else {
            break;
        }

        num_rules++;
    }

    printf("Firewall rules:\n");
    print_rules(rules, num_rules);

    return 0;
}