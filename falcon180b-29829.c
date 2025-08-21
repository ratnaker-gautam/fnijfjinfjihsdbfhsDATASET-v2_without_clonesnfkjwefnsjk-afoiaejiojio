//Falcon-180B DATASET v1.0 Category: Firewall ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_RULES 100

typedef struct {
    char ip[16];
    char mask[16];
    char action;
} rule_t;

void add_rule(rule_t *rules, int count, char *ip, char *mask, char action) {
    strcpy(rules[count].ip, ip);
    strcpy(rules[count].mask, mask);
    rules[count].action = action;
    count++;
}

int match_rule(rule_t *rules, int count, char *ip) {
    for (int i = 0; i < count; i++) {
        if (strcmp(rules[i].ip, ip) == 0 && strcmp(rules[i].mask, "255.255.255.255") == 0) {
            return rules[i].action;
        } else if (strcmp(rules[i].ip, ip) == 0 && strcmp(rules[i].mask, "255.255.255.0") == 0) {
            char subnet[16];
            sprintf(subnet, "%s.%d", rules[i].ip, (int)ip[15] & 0xFF);
            if (strcmp(subnet, ip) == 0) {
                return rules[i].action;
            }
        }
    }
    return -1;
}

void print_rules(rule_t *rules, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s %s %c\n", rules[i].ip, rules[i].mask, rules[i].action);
    }
}

int main() {
    rule_t rules[MAX_RULES];
    int count = 0;

    add_rule(rules, count, "192.168.0.1", "255.255.255.255", 'A');
    add_rule(rules, count, "192.168.0.2", "255.255.255.0", 'B');
    add_rule(rules, count, "192.168.0.3", "255.255.255.0", 'C');

    char ip[16];
    while (fgets(ip, sizeof(ip), stdin)!= NULL) {
        if (match_rule(rules, count, ip) == 'A') {
            printf("Access granted\n");
        } else if (match_rule(rules, count, ip) == 'B') {
            printf("Access denied\n");
        } else if (match_rule(rules, count, ip) == 'C') {
            printf("Access granted\n");
        } else {
            printf("Access denied\n");
        }
    }

    return 0;
}