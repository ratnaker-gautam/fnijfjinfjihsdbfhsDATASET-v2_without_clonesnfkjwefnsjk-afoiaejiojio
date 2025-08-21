//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_RULES 100
#define MAX_RULE_LENGTH 50

struct Rule {
    char *pattern;
    int action;
};

struct Rule rules[MAX_NUM_RULES];
int num_rules = 0;

void add_rule(char *pattern, int action) {
    if (num_rules >= MAX_NUM_RULES) {
        printf("Error: maximum number of rules reached.\n");
        exit(1);
    }
    rules[num_rules].pattern = strdup(pattern);
    rules[num_rules].action = action;
    num_rules++;
}

int match_rule(char *line) {
    int i;
    for (i = 0; i < num_rules; i++) {
        if (strstr(line, rules[i].pattern)!= NULL) {
            return rules[i].action;
        }
    }
    return 0;
}

void handle_line(char *line) {
    int action = match_rule(line);
    if (action == 1) {
        printf("Intrusion detected: %s\n", line);
        exit(1);
    }
}

int main() {
    char *log_file = "example.log";
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    fp = fopen(log_file, "r");
    if (fp == NULL) {
        printf("Error: cannot open log file.\n");
        exit(1);
    }

    add_rule("admin login", 1);
    add_rule("failed login", 1);
    add_rule("SQL injection", 1);

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character
        handle_line(line);
    }

    fclose(fp);
    return 0;
}