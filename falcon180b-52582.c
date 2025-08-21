//Falcon-180B DATASET v1.0 Category: Firewall ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char *rule;
    int action;
} firewall_rule_t;

firewall_rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *rule, int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        exit(1);
    }
    rules[num_rules].rule = strdup(rule);
    rules[num_rules].action = action;
    num_rules++;
}

int match_rule(char *packet) {
    for (int i = 0; i < num_rules; i++) {
        if (strstr(packet, rules[i].rule)!= NULL) {
            return rules[i].action;
        }
    }
    return 0;
}

int main() {
    add_rule("ALLOW tcp 80", 1);
    add_rule("DENY tcp 23", 0);
    add_rule("ALLOW udp 53", 1);

    char packet[MAX_RULE_LENGTH];
    while (fgets(packet, MAX_RULE_LENGTH, stdin)!= NULL) {
        int action = match_rule(packet);
        if (action == 1) {
            printf("Packet allowed.\n");
        } else {
            printf("Packet denied.\n");
        }
    }

    return 0;
}