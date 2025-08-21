//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 1000
#define MAX_ALERT_LENGTH 100

typedef struct {
    char *rule;
    int rule_length;
    char *alert;
    int alert_length;
} rule_t;

int main() {
    rule_t rules[MAX_RULES];
    int num_rules = 0;
    char line[MAX_RULE_LENGTH];
    char alert[MAX_ALERT_LENGTH];

    printf("Welcome to the Intrusion Detection System!\n");
    printf("Please enter the rules in the following format:\n");
    printf("Rule: <rule>\nAlert: <alert>\n");

    while (fgets(line, MAX_RULE_LENGTH, stdin)!= NULL) {
        if (strlen(line) > 0 && line[0]!= '#') {
            if (num_rules == MAX_RULES) {
                printf("Maximum number of rules reached.\n");
                break;
            }

            char *rule_ptr = strtok(line, ":");
            if (rule_ptr == NULL) {
                printf("Invalid rule format.\n");
                continue;
            }

            char *alert_ptr = strtok(NULL, ":");
            if (alert_ptr == NULL) {
                printf("Invalid rule format.\n");
                continue;
            }

            rules[num_rules].rule = strdup(rule_ptr);
            rules[num_rules].rule_length = strlen(rule_ptr);
            rules[num_rules].alert = strdup(alert_ptr);
            rules[num_rules].alert_length = strlen(alert_ptr);

            num_rules++;
        }
    }

    printf("Enter a string to scan:\n");
    fgets(line, MAX_RULE_LENGTH, stdin);
    int string_length = strlen(line);

    for (int i = 0; i < num_rules; i++) {
        char *rule_ptr = rules[i].rule;
        int rule_length = rules[i].rule_length;
        char *alert_ptr = rules[i].alert;
        int alert_length = rules[i].alert_length;

        int j = 0;
        while (j < string_length - rule_length + 1) {
            int match = 1;
            for (int k = 0; k < rule_length; k++) {
                if (line[j + k]!= rule_ptr[k]) {
                    match = 0;
                    break;
                }
            }

            if (match) {
                printf("Intrusion detected! Rule #%d matched:\n%s\n", i + 1, alert_ptr);
                break;
            }

            j++;
        }
    }

    return 0;
}