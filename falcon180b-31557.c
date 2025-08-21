//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RULES 100
#define MAX_PATTERNS 100
#define MAX_ACTIONS 100

typedef struct {
    char *pattern;
    char *action;
} Rule;

int num_rules = 0;
Rule rules[MAX_RULES];

int num_patterns = 0;
char patterns[MAX_PATTERNS][100];

int num_actions = 0;
char actions[MAX_ACTIONS][100];

void add_rule(char *pattern, char *action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Max number of rules reached.\n");
        return;
    }

    rules[num_rules].pattern = strdup(pattern);
    rules[num_rules].action = strdup(action);

    num_rules++;
}

void add_pattern(char *pattern) {
    if (num_patterns >= MAX_PATTERNS) {
        printf("Error: Max number of patterns reached.\n");
        return;
    }

    strcpy(patterns[num_patterns], pattern);

    num_patterns++;
}

void add_action(char *action) {
    if (num_actions >= MAX_ACTIONS) {
        printf("Error: Max number of actions reached.\n");
        return;
    }

    strcpy(actions[num_actions], action);

    num_actions++;
}

int match_pattern(char *input, char *pattern) {
    int i = 0, j = 0;

    while (i < strlen(input) && j < strlen(pattern)) {
        if (tolower(input[i])!= tolower(pattern[j])) {
            return 0;
        }

        i++;
        j++;
    }

    if (j!= strlen(pattern)) {
        return 0;
    }

    return 1;
}

void execute_action(char *action) {
    printf("Executing action: %s\n", action);
}

int main(int argc, char *argv[]) {
    add_rule("admin", "alert");
    add_rule("root", "alert");
    add_rule("login", "alert");

    add_pattern("admin");
    add_pattern("root");
    add_pattern("login");

    add_action("echo 'Intrusion detected!'");
    add_action("echo 'Alert sent.'");

    char input[100];
    printf("Enter input: ");
    scanf("%s", input);

    int i = 0;

    while (i < num_rules) {
        if (match_pattern(input, rules[i].pattern)) {
            printf("Rule matched: %s\n", rules[i].pattern);

            execute_action(rules[i].action);

            break;
        }

        i++;
    }

    return 0;
}