//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_RULES 100
#define MAX_ACTIONS 10

typedef struct {
    char pattern[MAX_LOG_SIZE];
    char action[MAX_ACTIONS][MAX_LOG_SIZE];
    int action_count;
} DetectionRule;

typedef struct {
    DetectionRule rules[MAX_RULES];
    int rule_count;
} IDSConfig;

void load_rules(IDSConfig *config, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening rules file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LOG_SIZE];
    config->rule_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (config->rule_count >= MAX_RULES)
            break;
        char *pattern = strtok(line, " ");
        strncpy(config->rules[config->rule_count].pattern, pattern, MAX_LOG_SIZE);
        config->rules[config->rule_count].action_count = 0;

        char *action;
        while ((action = strtok(NULL, " "))) {
            strncpy(config->rules[config->rule_count].action[config->rules[config->rule_count].action_count], action, MAX_LOG_SIZE);
            config->rules[config->rule_count].action_count++;
        }

        config->rule_count++;
    }

    fclose(file);
}

void log_event(const char *message) {
    FILE *file = fopen("ids_log.txt", "a");
    if (file) {
        time_t now = time(NULL);
        fprintf(file, "[%s] %s\n", ctime(&now), message);
        fclose(file);
    } else {
        perror("Error writing to log file");
    }
}

void execute_action(const char *action) {
    printf("Executing action: %s\n", action);
    // Add more complex actions here (e.g., blocking a user, sending alerts, etc.)
}

void check_logs(IDSConfig *config) {
    FILE *file = fopen("system_log.txt", "r");
    if (!file) {
        perror("Error opening system log file");
        return;
    }

    char line[MAX_LOG_SIZE];
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < config->rule_count; i++) {
            if (strstr(line, config->rules[i].pattern)) {
                log_event(line);

                for (int j = 0; j < config->rules[i].action_count; j++) {
                    execute_action(config->rules[i].action[j]);
                }
                break; // No need to check other rules for this log entry
            }
        }
    }

    fclose(file);
}

void print_rules(IDSConfig *config) {
    printf("Loaded Rules:\n");
    for (int i = 0; i < config->rule_count; i++) {
        printf("Pattern: %s, Actions:", config->rules[i].pattern);
        for (int j = 0; j < config->rules[i].action_count; j++) {
            printf(" %s", config->rules[i].action[j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <rules_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    IDSConfig config;
    load_rules(&config, argv[1]);
    print_rules(&config);

    // Check logs periodically (for demonstration, only check once)
    check_logs(&config);

    return EXIT_SUCCESS;
}