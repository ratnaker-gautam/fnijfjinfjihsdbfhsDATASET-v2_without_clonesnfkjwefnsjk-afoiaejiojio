//Falcon-180B DATASET v1.0 Category: Firewall ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 1000
#define MAX_RULE_LENGTH 200

typedef struct {
    char *rule;
    int allow;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *rule, int allow) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Too many rules.\n");
        return;
    }

    rules[num_rules].rule = strdup(rule);
    rules[num_rules].allow = allow;
    num_rules++;
}

int match_rule(char *packet) {
    int i;
    for (i = 0; i < num_rules; i++) {
        if (strstr(packet, rules[i].rule)) {
            return rules[i].allow;
        }
    }
    return 0;
}

int main() {
    char packet[MAX_RULE_LENGTH];
    int allow = 0;

    printf("Firewall Initialized.\n");

    while (1) {
        printf("Enter a packet to check (or type 'exit' to quit): ");
        fgets(packet, MAX_RULE_LENGTH, stdin);

        if (strcmp(packet, "exit") == 0) {
            break;
        }

        allow = match_rule(packet);

        if (allow == 0) {
            printf("Packet dropped.\n");
        } else {
            printf("Packet allowed.\n");
        }
    }

    return 0;
}