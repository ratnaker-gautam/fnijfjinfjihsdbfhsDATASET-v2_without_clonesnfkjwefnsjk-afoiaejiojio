//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char ip[16];
    char port[6];
    char action[2];
} Rule;

Rule rules[100];
int numRules = 0;

void addRule(char* ip, char* port, char* action) {
    Rule rule;
    strcpy(rule.ip, ip);
    strcpy(rule.port, port);
    strcpy(rule.action, action);

    rules[numRules] = rule;
    numRules++;
}

void printRules() {
    printf("Rules:\n");
    for (int i = 0; i < numRules; i++) {
        printf("Rule %d:\n", i+1);
        printf("IP: %s\n", rules[i].ip);
        printf("Port: %s\n", rules[i].port);
        printf("Action: %s\n", rules[i].action);
        printf("\n");
    }
}

void applyRules(char* ip, char* port) {
    for (int i = 0; i < numRules; i++) {
        Rule rule = rules[i];
        if (strcmp(ip, rule.ip) == 0 && strcmp(port, rule.port) == 0) {
            if (strcmp(rule.action, "a") == 0) {
                printf("Rule applied: %s\n", rule.action);
            } else if (strcmp(rule.action, "d") == 0) {
                printf("Rule denied: %s\n", rule.action);
            }
            return;
        }
    }

    printf("No rule found for %s:%s\n", ip, port);
}

int main() {
    addRule("192.168.1.1", "80", "a");
    addRule("192.168.1.2", "443", "d");

    printRules();

    applyRules("192.168.1.1", "80");
    applyRules("192.168.1.2", "443");
    applyRules("192.168.1.3", "80");

    return 0;
}