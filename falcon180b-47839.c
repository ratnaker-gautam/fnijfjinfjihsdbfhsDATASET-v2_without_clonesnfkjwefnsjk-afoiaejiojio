//Falcon-180B DATASET v1.0 Category: Firewall ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RULES 100
#define MAX_RULE_LEN 100
#define MAX_IP_LEN 16

typedef struct {
    char ip[MAX_IP_LEN];
    char action;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *ip, char action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached\n");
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
    add_rule("127.0.0.1", 'a');
    add_rule("192.168.0.1", 'b');

    char ip[MAX_IP_LEN];
    while (fgets(ip, MAX_IP_LEN, stdin)!= NULL) {
        ip[strcspn(ip, "\n")] = '\0';
        if (check_rule(ip)) {
            printf("Access granted\n");
        } else {
            printf("Access denied\n");
        }
    }

    return 0;
}