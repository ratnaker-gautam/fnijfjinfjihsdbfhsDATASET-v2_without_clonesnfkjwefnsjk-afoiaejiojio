//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_RULES 100
#define MAX_RULE_LEN 100

// Rule structure
typedef struct rule {
    char pattern[MAX_RULE_LEN];
    int action;
} rule_t;

// Rule database
rule_t rules[MAX_RULES];

// Initialize the rule database
void init_rules() {
    // Add some sample rules
    strcpy(rules[0].pattern, ".*\\.exe$");
    rules[0].action = 1; // Block
    strcpy(rules[1].pattern, ".*\\.zip$");
    rules[1].action = 2; // Quarantine
}

// Detect intrusions by matching patterns against events
void detect_intrusion(char *event) {
    for (int i = 0; i < MAX_RULES; i++) {
        if (strstr(event, rules[i].pattern) != NULL) {
            // Rule match found
            int action = rules[i].action;
            switch (action) {
                case 1:
                    printf("Blocking event: %s\n", event);
                    break;
                case 2:
                    printf("Quarantining event: %s\n", event);
                    break;
            }
        }
    }
}

int main() {
    // Initialize the rule database
    init_rules();

    // Event loop
    while (1) {
        // Read the next event from the log file
        char event[MAX_RULE_LEN];
        if (fgets(event, MAX_RULE_LEN, stdin) == NULL) {
            break;
        }

        // Detect intrusions
        detect_intrusion(event);
    }

    return 0;
}