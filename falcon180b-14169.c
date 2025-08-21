//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80

struct rule {
    char source_ip[16];
    char dest_ip[16];
    char action;
};

void add_rule(struct rule *rules, int num_rules, char *rule_str) {
    int i;
    for (i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].source_ip, "") == 0 && strcmp(rules[i].dest_ip, "") == 0) {
            strcpy(rules[i].source_ip, rule_str);
            strcpy(rules[i].dest_ip, "");
            rules[i].action = 'A';
            return;
        } else if (strcmp(rules[i].source_ip, "") == 0 && strcmp(rules[i].dest_ip, rule_str) == 0) {
            strcpy(rules[i].source_ip, "");
            strcpy(rules[i].dest_ip, rule_str);
            rules[i].action = 'D';
            return;
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_RULE_LENGTH];
    struct rule rules[MAX_RULES];
    int num_rules = 0;

    input_file = fopen("firewall_rules.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_RULE_LENGTH, input_file)!= NULL) {
        add_rule(rules, num_rules, line);
        num_rules++;
    }

    fclose(input_file);

    printf("Firewall rules:\n");
    for (int i = 0; i < num_rules; i++) {
        printf("%s %c %s\n", rules[i].source_ip, rules[i].action, rules[i].dest_ip);
    }

    return 0;
}