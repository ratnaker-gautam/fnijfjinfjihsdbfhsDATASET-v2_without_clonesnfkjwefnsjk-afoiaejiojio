//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 1000

typedef struct {
    char* pattern;
    int count;
    time_t last_match;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char* pattern) {
    rule_t* rule = &rules[num_rules];
    rule->pattern = strdup(pattern);
    rule->count = 0;
    rule->last_match = 0;
    num_rules++;
}

int match_rule(char* input, int index) {
    rule_t* rule = &rules[index];
    if (strstr(input, rule->pattern)!= NULL) {
        rule->count++;
        rule->last_match = time(NULL);
        return 1;
    }
    return 0;
}

void print_rules() {
    printf("Rules:\n");
    for (int i = 0; i < num_rules; i++) {
        printf("%d. %s\n", i, rules[i].pattern);
    }
}

int main() {
    add_rule("admin");
    add_rule("root");
    add_rule("guest");

    while (1) {
        char input[MAX_RULE_LENGTH];
        printf("Enter input: ");
        fgets(input, MAX_RULE_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (int i = 0; i < num_rules; i++) {
            if (match_rule(input, i)) {
                printf("Rule %d matched: %s\n", i, rules[i].pattern);
            }
        }
    }

    return 0;
}