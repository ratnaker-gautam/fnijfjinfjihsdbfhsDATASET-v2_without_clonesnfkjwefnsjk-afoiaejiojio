//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

struct rule {
    char *pattern;
    int action;
};

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <rule_file> <data_file>\n", argv[0]);
        return 1;
    }

    FILE *rule_file = fopen(argv[1], "r");
    if (rule_file == NULL) {
        printf("Error opening rule file: %s\n", argv[1]);
        return 1;
    }

    struct rule rules[MAX_RULES];
    int num_rules = 0;

    char line[MAX_RULE_LENGTH];
    while (fgets(line, MAX_RULE_LENGTH, rule_file)!= NULL) {
        if (num_rules >= MAX_RULES) {
            printf("Error: Too many rules\n");
            return 1;
        }

        char *pattern = strtok(line, " ");
        if (pattern == NULL) {
            continue;
        }

        rules[num_rules].pattern = strdup(pattern);
        rules[num_rules].action = 0; // Default action is allow

        num_rules++;
    }

    fclose(rule_file);

    FILE *data_file = fopen(argv[2], "r");
    if (data_file == NULL) {
        printf("Error opening data file: %s\n", argv[2]);
        return 1;
    }

    char data[MAX_RULE_LENGTH];
    while (fgets(data, MAX_RULE_LENGTH, data_file)!= NULL) {
        int matched = 0;
        for (int i = 0; i < num_rules; i++) {
            if (strstr(data, rules[i].pattern)!= NULL) {
                matched = 1;
                if (rules[i].action == 1) {
                    printf("Intrusion detected: %s\n", rules[i].pattern);
                } else {
                    printf("Potential intrusion: %s\n", rules[i].pattern);
                }
                break;
            }
        }

        if (!matched) {
            printf("Clean data: %s\n", data);
        }
    }

    fclose(data_file);

    return 0;
}