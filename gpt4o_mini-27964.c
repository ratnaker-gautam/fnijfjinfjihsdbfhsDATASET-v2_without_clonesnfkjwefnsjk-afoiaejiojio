//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_RULES 100
#define MAX_INPUT_LENGTH 256
#define LOG_FILE "intrusion_log.txt"

typedef struct {
    char pattern[MAX_INPUT_LENGTH];
    char description[MAX_INPUT_LENGTH];
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void load_rules() {
    strcpy(rules[rule_count].pattern, "DROP");
    strcpy(rules[rule_count].description, "Potential SQL Injection Attempt");
    rule_count++;

    strcpy(rules[rule_count].pattern, "UNION SELECT");
    strcpy(rules[rule_count].description, "Possible Data Extraction Attack");
    rule_count++;

    strcpy(rules[rule_count].pattern, "OR '1'='1'");
    strcpy(rules[rule_count].description, "SQL Injection - Always True Condition");
    rule_count++;
}

void log_intrusion(const char* input, const char* description) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    fprintf(log_file, "%04d-%02d-%02d %02d:%02d:%02d - Detected: '%s' - Reason: %s\n",
            tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
            tm.tm_hour, tm.tm_min, tm.tm_sec, input, description);
    fclose(log_file);
}

int check_input(const char* input) {
    for (int i = 0; i < rule_count; i++) {
        if (strstr(input, rules[i].pattern) != NULL) {
            log_intrusion(input, rules[i].description);
            return 1;  // Intrusion detected
        }
    }
    return 0;  // No intrusion
}

void monitor_input() {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Enter input to be monitored (or type 'exit' to quit): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (check_input(input)) {
            printf("Intrusion detected: %s\n", input);
        } else {
            printf("Input is safe: %s\n", input);
        }
    }
}

int main() {
    load_rules();
    monitor_input();
    return 0;
}