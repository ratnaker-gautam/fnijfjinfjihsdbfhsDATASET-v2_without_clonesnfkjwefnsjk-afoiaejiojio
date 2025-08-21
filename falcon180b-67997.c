//Falcon-180B DATASET v1.0 Category: Firewall ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define ALLOW 1
#define DENY 0

typedef struct {
    char ip[16];
    char mask[16];
    int action;
} Rule;

Rule rules[MAX_RULES];
int num_rules = 0;

void add_rule(char* ip, char* mask, int action) {
    strncpy(rules[num_rules].ip, ip, 16);
    strncpy(rules[num_rules].mask, mask, 16);
    rules[num_rules].action = action;
    num_rules++;
}

int match_rule(char* ip) {
    int i;
    for (i = 0; i < num_rules; i++) {
        if ((rules[i].action == ALLOW) && match_ip(ip, rules[i].ip, rules[i].mask)) {
            return ALLOW;
        } else if ((rules[i].action == DENY) && match_ip(ip, rules[i].ip, rules[i].mask)) {
            return DENY;
        }
    }
    return ALLOW;
}

int match_ip(char* ip1, char* ip2, char* mask) {
    int i;
    for (i = 0; i < strlen(mask); i++) {
        if (mask[i]!= '*' && mask[i]!= ip1[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    add_rule("192.168.1.1", "255.255.255.0", ALLOW);
    add_rule("192.168.1.2", "255.255.255.0", DENY);
    char* ip = "192.168.1.1";
    int result = match_rule(ip);
    if (result == ALLOW) {
        printf("Allowed\n");
    } else {
        printf("Denied\n");
    }
    return 0;
}