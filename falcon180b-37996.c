//Falcon-180B DATASET v1.0 Category: Firewall ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_IP_LENGTH 16

typedef struct {
    char rule[MAX_RULE_LENGTH];
    bool allowed;
} rule_t;

typedef struct {
    char ip[MAX_IP_LENGTH];
    bool allowed;
} ip_t;

rule_t rules[MAX_RULES];
ip_t ips[MAX_RULES];
int num_rules = 0;
int num_ips = 0;

void add_rule(char* rule) {
    strcpy(rules[num_rules].rule, rule);
    rules[num_rules].allowed = true;
    num_rules++;
}

void add_ip(char* ip) {
    strcpy(ips[num_ips].ip, ip);
    ips[num_ips].allowed = true;
    num_ips++;
}

bool is_allowed(char* ip) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(ips[i].ip, ip) == 0) {
            return rules[i].allowed;
        }
    }
    return false;
}

int main() {
    add_rule("allow all");
    add_ip("192.168.0.1");
    add_ip("192.168.0.2");
    add_ip("192.168.0.3");

    char* test_ip = "192.168.0.2";
    if (is_allowed(test_ip)) {
        printf("%s is allowed.\n", test_ip);
    } else {
        printf("%s is not allowed.\n", test_ip);
    }

    return 0;
}