//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_ALERT_MESSAGES 100

struct rule {
    char *pattern;
    int action;
};

struct alert_message {
    char *message;
};

int main() {
    int num_rules = 0;
    struct rule rules[MAX_RULES];
    int num_alert_messages = 0;
    struct alert_message alert_messages[MAX_ALERT_MESSAGES];

    // Initialize rules
    rules[num_rules].pattern = "admin";
    rules[num_rules].action = 1;
    num_rules++;

    rules[num_rules].pattern = "password";
    rules[num_rules].action = 2;
    num_rules++;

    // Initialize alert messages
    alert_messages[num_alert_messages].message = "Possible admin access detected.";
    num_alert_messages++;

    alert_messages[num_alert_messages].message = "Possible password access detected.";
    num_alert_messages++;

    // Simulate network traffic
    char *traffic = "GET /admin HTTP/1.1\r\n";
    int traffic_length = strlen(traffic);

    // Match traffic against rules
    int i;
    for (i = 0; i < num_rules; i++) {
        if (strstr(traffic, rules[i].pattern)) {
            printf("Rule %d matched: %s\n", i, rules[i].pattern);
            if (rules[i].action == 1) {
                printf("%s\n", alert_messages[0].message);
            } else if (rules[i].action == 2) {
                printf("%s\n", alert_messages[1].message);
            }
        }
    }

    return 0;
}