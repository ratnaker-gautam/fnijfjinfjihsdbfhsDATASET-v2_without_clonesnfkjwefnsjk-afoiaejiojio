//Falcon-180B DATASET v1.0 Category: Firewall ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char *keyword;
    int action;
} Rule;

int main() {
    FILE *input_file;
    char input_line[MAX_LINE_LENGTH];
    char *token;
    int num_rules = 0;
    Rule rules[MAX_NUM_RULES];

    input_file = fopen("firewall_rules.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_line, MAX_LINE_LENGTH, input_file)!= NULL) {
        token = strtok(input_line, " ");
        if (token == NULL) {
            continue;
        }

        if (num_rules >= MAX_NUM_RULES) {
            printf("Error: Too many rules.\n");
            exit(1);
        }

        rules[num_rules].keyword = strdup(token);
        rules[num_rules].action = 0; // Allow by default

        if (strcmp(token, "DENY") == 0) {
            rules[num_rules].action = 1; // Deny
        }

        num_rules++;
    }

    fclose(input_file);

    char *input_buffer = malloc(MAX_LINE_LENGTH);
    while (fgets(input_buffer, MAX_LINE_LENGTH, stdin)!= NULL) {
        int match_found = 0;
        for (int i = 0; i < num_rules; i++) {
            char *input_token = strtok(input_buffer, " ");
            if (input_token == NULL) {
                break;
            }

            if (strcmp(input_token, rules[i].keyword) == 0) {
                match_found = 1;
                if (rules[i].action == 1) {
                    printf("DENY: %s\n", input_buffer);
                } else {
                    printf("ALLOW: %s\n", input_buffer);
                }
                break;
            }
        }

        if (!match_found) {
            printf("ALLOW: %s\n", input_buffer);
        }
    }

    free(input_buffer);
    return 0;
}