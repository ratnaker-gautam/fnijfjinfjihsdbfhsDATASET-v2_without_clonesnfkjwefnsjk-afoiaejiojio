//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80

typedef struct {
    char rule[MAX_RULE_LENGTH];
    int action;
} Rule;

int main() {
    char input[MAX_RULE_LENGTH];
    int num_rules = 0;
    Rule rules[MAX_RULES];

    printf("Enter firewall rules in the format 'rule action'\n");
    while (fgets(input, MAX_RULE_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        if (num_rules >= MAX_RULES) {
            printf("Maximum number of rules reached.\n");
            exit(1);
        }
        strcpy(rules[num_rules].rule, input);
        rules[num_rules].action = 0;
        num_rules++;
    }

    printf("Enter packets to filter:\n");
    while (fgets(input, MAX_RULE_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        for (int i = 0; i < num_rules; i++) {
            if (strstr(input, rules[i].rule)) {
                rules[i].action = 1;
                break;
            }
        }
    }

    for (int i = 0; i < num_rules; i++) {
        if (rules[i].action == 1) {
            printf("Rule %d matched.\n", i + 1);
        } else {
            printf("Rule %d did not match.\n", i + 1);
        }
    }

    return 0;
}