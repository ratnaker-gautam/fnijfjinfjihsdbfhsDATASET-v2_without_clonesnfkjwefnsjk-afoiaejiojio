//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of intrusion detection rules
#define MAX_RULES 100

// Define the intrusion detection rule structure
typedef struct {
    char *pattern;
    int priority;
} rule_t;

// Define the intrusion detection system structure
typedef struct {
    rule_t rules[MAX_RULES];
    int num_rules;
} ids_t;

// Initialize the intrusion detection system
ids_t *ids_init() {
    ids_t *ids = malloc(sizeof(ids_t));
    if (ids == NULL) {
        return NULL;
    }

    ids->num_rules = 0;

    return ids;
}

// Add a rule to the intrusion detection system
int ids_add_rule(ids_t *ids, char *pattern, int priority) {
    if (ids->num_rules >= MAX_RULES) {
        return -1;
    }

    ids->rules[ids->num_rules].pattern = strdup(pattern);
    ids->rules[ids->num_rules].priority = priority;
    ids->num_rules++;

    return 0;
}

// Remove a rule from the intrusion detection system
int ids_remove_rule(ids_t *ids, int index) {
    if (index < 0 || index >= ids->num_rules) {
        return -1;
    }

    free(ids->rules[index].pattern);
    for (int i = index + 1; i < ids->num_rules; i++) {
        ids->rules[i - 1] = ids->rules[i];
    }
    ids->num_rules--;

    return 0;
}

// Scan a file for intrusions
int ids_scan_file(ids_t *ids, char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        for (int i = 0; i < ids->num_rules; i++) {
            if (strstr(line, ids->rules[i].pattern) != NULL) {
                printf("Intrusion detected: %s\n", ids->rules[i].pattern);
            }
        }
    }

    fclose(fp);

    return 0;
}

// Free the intrusion detection system
void ids_free(ids_t *ids) {
    for (int i = 0; i < ids->num_rules; i++) {
        free(ids->rules[i].pattern);
    }
    free(ids);
}

int main() {
    // Initialize the intrusion detection system
    ids_t *ids = ids_init();
    if (ids == NULL) {
        return EXIT_FAILURE;
    }

    // Add some rules to the intrusion detection system
    ids_add_rule(ids, "root", 10);
    ids_add_rule(ids, "password", 10);
    ids_add_rule(ids, "127.0.0.1", 5);
    ids_add_rule(ids, "192.168.1.1", 5);

    // Scan a file for intrusions
    ids_scan_file(ids, "log.txt");

    // Free the intrusion detection system
    ids_free(ids);

    return EXIT_SUCCESS;
}