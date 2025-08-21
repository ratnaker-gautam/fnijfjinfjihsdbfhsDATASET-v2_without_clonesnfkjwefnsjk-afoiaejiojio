//Falcon-180B DATASET v1.0 Category: Firewall ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char *pattern;
    int action;
} Rule;

Rule rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *pattern, int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules (%d) reached.\n", MAX_RULES);
        exit(1);
    }

    rules[num_rules].pattern = strdup(pattern);
    rules[num_rules].action = action;

    num_rules++;
}

int match_rule(char *packet) {
    int i;

    for (i = 0; i < num_rules; i++) {
        if (strstr(packet, rules[i].pattern)!= NULL) {
            return rules[i].action;
        }
    }

    return 0;
}

int main() {
    int i, j;

    // Add some sample rules
    add_rule("GET /", 1);
    add_rule("POST /login", 1);
    add_rule("DELETE /admin", 0);

    // Simulate some network traffic
    for (i = 0; i < 100; i++) {
        char packet[MAX_RULE_LENGTH];

        sprintf(packet, "GET /user%d HTTP/1.1", i);
        if (match_rule(packet) == 1) {
            printf("Packet %d allowed.\n", i);
        } else {
            printf("Packet %d denied.\n", i);
        }

        sprintf(packet, "POST /login HTTP/1.1");
        if (match_rule(packet) == 1) {
            printf("Packet %d allowed.\n", i);
        } else {
            printf("Packet %d denied.\n", i);
        }

        sprintf(packet, "DELETE /admin HTTP/1.1");
        if (match_rule(packet) == 1) {
            printf("Packet %d allowed.\n", i);
        } else {
            printf("Packet %d denied.\n", i);
        }
    }

    return 0;
}