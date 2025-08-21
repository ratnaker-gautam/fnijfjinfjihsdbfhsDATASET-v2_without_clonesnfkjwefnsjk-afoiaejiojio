//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define TRUE 1
#define FALSE 0

typedef struct {
    char *pattern;
    int size;
    int (*match)(char *, int);
} Rule;

int match_exact(char *string, int size) {
    return (strcmp(string, "EXACT_MATCH") == 0);
}

int match_substring(char *string, int size) {
    char *substring = "SUBSTRING";
    int substring_size = strlen(substring);

    return (strstr(string, substring)!= NULL);
}

int match_regex(char *string, int size) {
    char *regex = "REGEX";
    int regex_size = strlen(regex);

    return (regexec(regex, string, 0, NULL, 0) == 0);
}

void print_rule(Rule rule) {
    printf("Pattern: %s\n", rule.pattern);
    printf("Size: %d\n", rule.size);
    printf("Match function: %p\n", rule.match);
}

int main() {
    Rule rules[] = {
        {"EXACT_MATCH", 10, match_exact},
        {"SUBSTRING", 8, match_substring},
        {"REGEX", 5, match_regex}
    };

    int num_rules = sizeof(rules) / sizeof(Rule);

    char *input_string = "This is a test string that contains a SUBSTRING.";
    int input_size = strlen(input_string);

    int i;
    for (i = 0; i < num_rules; i++) {
        if (rules[i].match(input_string, input_size)) {
            printf("Rule %d matched!\n", i + 1);
        }
    }

    return 0;
}