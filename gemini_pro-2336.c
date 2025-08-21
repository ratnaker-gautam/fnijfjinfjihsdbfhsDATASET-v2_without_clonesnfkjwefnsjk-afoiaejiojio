//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of an IP address
#define IP_ADDR_LEN 16

// Define the maximum number of rules
#define MAX_RULES 100

// Define the maximum size of a rule
#define RULE_LEN 256

// Define the structure of a rule
typedef struct {
    char *pattern;
    int action;
} rule_t;

// Define the structure of an intrusion detection system
typedef struct {
    rule_t *rules;
    int num_rules;
} ids_t;

// Create a new intrusion detection system
ids_t *ids_new() {
    ids_t *ids = malloc(sizeof(ids_t));
    if (ids == NULL) {
        return NULL;
    }

    ids->rules = NULL;
    ids->num_rules = 0;

    return ids;
}

// Free the memory allocated for an intrusion detection system
void ids_free(ids_t *ids) {
    if (ids == NULL) {
        return;
    }

    for (int i = 0; i < ids->num_rules; i++) {
        free(ids->rules[i].pattern);
    }

    free(ids->rules);
    free(ids);
}

// Add a new rule to an intrusion detection system
int ids_add_rule(ids_t *ids, char *pattern, int action) {
    if (ids == NULL || pattern == NULL) {
        return -1;
    }

    // Allocate memory for the new rule
    rule_t *rule = malloc(sizeof(rule_t));
    if (rule == NULL) {
        return -1;
    }

    // Copy the pattern and action into the new rule
    rule->pattern = strdup(pattern);
    rule->action = action;

    // Add the new rule to the list of rules
    ids->rules = realloc(ids->rules, (ids->num_rules + 1) * sizeof(rule_t));
    if (ids->rules == NULL) {
        free(rule);
        return -1;
    }

    ids->rules[ids->num_rules++] = *rule;

    return 0;
}

// Check if an IP address matches a rule
int ids_match(ids_t *ids, char *ip_addr) {
    if (ids == NULL || ip_addr == NULL) {
        return -1;
    }

    // Loop through each rule and check if the IP address matches the pattern
    for (int i = 0; i < ids->num_rules; i++) {
        if (strstr(ip_addr, ids->rules[i].pattern) != NULL) {
            return ids->rules[i].action;
        }
    }

    // No match found
    return 0;
}

// Test the intrusion detection system
int main() {
    // Create a new intrusion detection system
    ids_t *ids = ids_new();

    // Add some rules to the intrusion detection system
    ids_add_rule(ids, "192.168.1.1", 1);
    ids_add_rule(ids, "192.168.1.2", 2);
    ids_add_rule(ids, "192.168.1.3", 3);

    // Check if some IP addresses match the rules
    printf("192.168.1.1: %d\n", ids_match(ids, "192.168.1.1"));
    printf("192.168.1.2: %d\n", ids_match(ids, "192.168.1.2"));
    printf("192.168.1.3: %d\n", ids_match(ids, "192.168.1.3"));
    printf("192.168.1.4: %d\n", ids_match(ids, "192.168.1.4"));

    // Free the memory allocated for the intrusion detection system
    ids_free(ids);

    return 0;
}