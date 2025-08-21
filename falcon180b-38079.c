//Falcon-180B DATASET v1.0 Category: Firewall ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80
#define MAX_RULE_PARTS 10

typedef struct {
    char action;
    char protocol;
    char source_ip[16];
    char dest_ip[16];
    char source_port[6];
    char dest_port[6];
} Rule;

void add_rule(Rule* rules, int count, char* line) {
    char* parts[MAX_RULE_PARTS];
    int num_parts = 0;
    char* token = strtok(line, " ");
    while(token!= NULL && num_parts < MAX_RULE_PARTS) {
        parts[num_parts++] = token;
        token = strtok(NULL, " ");
    }
    if(num_parts == MAX_RULE_PARTS) {
        printf("Error: rule is too long.\n");
        return;
    }
    if(num_parts < 6) {
        printf("Error: rule is missing fields.\n");
        return;
    }
    Rule rule;
    strcpy(rule.action, parts[0]);
    strcpy(rule.protocol, parts[1]);
    strcpy(rule.source_ip, parts[2]);
    strcpy(rule.dest_ip, parts[3]);
    strcpy(rule.source_port, parts[4]);
    strcpy(rule.dest_port, parts[5]);
    rules[count] = rule;
}

int main() {
    FILE* rules_file = fopen("firewall_rules.txt", "r");
    if(rules_file == NULL) {
        printf("Error: could not open rules file.\n");
        return 1;
    }
    Rule rules[MAX_RULES];
    int count = 0;
    char line[MAX_RULE_LENGTH];
    while(fgets(line, MAX_RULE_LENGTH, rules_file)!= NULL) {
        add_rule(rules, count++, line);
    }
    fclose(rules_file);

    printf("Firewall rules:\n");
    for(int i = 0; i < count; i++) {
        printf("%d. %s %s %s:%s -> %s:%s\n", i+1, rules[i].action, rules[i].protocol, rules[i].source_ip, rules[i].source_port, rules[i].dest_ip, rules[i].dest_port);
    }

    return 0;
}