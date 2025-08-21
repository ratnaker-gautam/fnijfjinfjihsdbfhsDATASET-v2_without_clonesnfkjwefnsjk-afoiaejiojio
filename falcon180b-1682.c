//Falcon-180B DATASET v1.0 Category: Firewall ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_RULES 100
#define MAX_RULE_LEN 1024
#define MAX_IP_LEN 16
#define MAX_PORT_LEN 6

typedef struct {
    char ip[MAX_IP_LEN];
    char port[MAX_PORT_LEN];
    bool allow;
} rule_t;

int num_rules = 0;
rule_t rules[MAX_RULES];

void add_rule(char *ip, char *port, bool allow) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }

    strncpy(rules[num_rules].ip, ip, MAX_IP_LEN);
    strncpy(rules[num_rules].port, port, MAX_PORT_LEN);
    rules[num_rules].allow = allow;

    num_rules++;
}

bool check_rule(char *ip, char *port) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].ip, ip) == 0 && strcmp(rules[i].port, port) == 0) {
            return rules[i].allow;
        }
    }

    return false;
}

int main() {
    add_rule("192.168.1.100", "80", true);
    add_rule("10.0.0.1", "443", false);

    char ip[MAX_IP_LEN];
    char port[MAX_PORT_LEN];

    while (true) {
        printf("Enter IP address: ");
        fgets(ip, MAX_IP_LEN, stdin);
        ip[strcspn(ip, "\n")] = '\0';

        printf("Enter port number: ");
        fgets(port, MAX_PORT_LEN, stdin);
        port[strcspn(port, "\n")] = '\0';

        bool allow = check_rule(ip, port);

        if (allow) {
            printf("Access granted.\n");
        } else {
            printf("Access denied.\n");
        }
    }

    return 0;
}