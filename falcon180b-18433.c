//Falcon-180B DATASET v1.0 Category: Firewall ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_INPUT_LENGTH 1000

typedef struct {
    char source_ip[16];
    char dest_ip[16];
    char port[6];
    int action;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *source_ip, char *dest_ip, char *port, int action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules reached.\n");
        return;
    }

    strncpy(rules[num_rules].source_ip, source_ip, 16);
    strncpy(rules[num_rules].dest_ip, dest_ip, 16);
    strncpy(rules[num_rules].port, port, 6);
    rules[num_rules].action = action;

    num_rules++;
}

int match_rule(char *source_ip, char *dest_ip, char *port) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].source_ip, source_ip) == 0 &&
            strcmp(rules[i].dest_ip, dest_ip) == 0 &&
            strcmp(rules[i].port, port) == 0) {
            return rules[i].action;
        }
    }

    return -1;
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char source_ip[16];
    char dest_ip[16];
    char port[6];

    add_rule("192.168.1.1", "192.168.1.2", "80", 1);
    add_rule("192.168.1.2", "192.168.1.1", "80", 1);
    add_rule("192.168.1.1", "192.168.1.2", "443", 1);
    add_rule("192.168.1.2", "192.168.1.1", "443", 1);
    add_rule("192.168.1.1", "192.168.1.2", "22", 0);
    add_rule("192.168.1.2", "192.168.1.1", "22", 0);

    printf("Enter source IP: ");
    scanf("%s", source_ip);
    printf("Enter destination IP: ");
    scanf("%s", dest_ip);
    printf("Enter port: ");
    scanf("%s", port);

    int action = match_rule(source_ip, dest_ip, port);

    if (action == 1) {
        printf("Packet allowed.\n");
    } else {
        printf("Packet denied.\n");
    }

    return 0;
}