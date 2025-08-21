//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOG_SIZE 1024
#define MAX_RULE_SIZE 256
#define MAX_RULES 100

typedef struct Rule {
    char pattern[MAX_RULE_SIZE];
    char description[MAX_RULE_SIZE];
} Rule;

typedef struct LogEntry {
    char message[MAX_LOG_SIZE];
    time_t timestamp;
} LogEntry;

Rule rules[MAX_RULES];
int rule_count = 0;

LogEntry logs[MAX_LOG_SIZE];
int log_count = 0;

// Function prototypes
void load_rules(const char *filename);
void log_event(const char *message);
void check_for_intrusions();
void report_intrusion(const char *message);
void display_logs();
void display_rules();

int main() {
    load_rules("rules.txt");
    
    while (1) {
        char input[MAX_LOG_SIZE];
        printf("Enter a log message (type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;  // Remove trailing newline
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        log_event(input);
        check_for_intrusions();
        display_logs();
    }

    return 0;
}

void load_rules(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open rules file");
        exit(EXIT_FAILURE);
    }

    while (fgets(rules[rule_count].pattern, sizeof(rules[rule_count].pattern), file) != NULL && rule_count < MAX_RULES) {
        char *newline = strchr(rules[rule_count].pattern, '\n');
        if (newline) *newline = 0;  // Remove newline character

        strcpy(rules[rule_count].description, "Basic intrusion rule for pattern");
        rule_count++;
    }

    fclose(file);
}

void log_event(const char *message) {
    if (log_count < MAX_LOG_SIZE) {
        strcpy(logs[log_count].message, message);
        logs[log_count].timestamp = time(NULL);
        log_count++;
    } else {
        fprintf(stderr, "Log limit reached. Cannot log more events.\n");
    }
}

void check_for_intrusions() {
    for (int i = 0; i < log_count; i++) {
        for (int j = 0; j < rule_count; j++) {
            if (strstr(logs[i].message, rules[j].pattern) != NULL) {
                report_intrusion(logs[i].message);
            }
        }
    }
}

void report_intrusion(const char *message) {
    printf("Intrusion detected! Log: %s\n", message);
}

void display_logs() {
    printf("\nCurrent logs:\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%ld] %s\n", logs[i].timestamp, logs[i].message);
    }
    printf("Total logs: %d\n\n", log_count);
}

void display_rules() {
    printf("\nCurrent rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("Pattern: '%s' - Description: '%s'\n", rules[i].pattern, rules[i].description);
    }
    printf("Total rules: %d\n\n", rule_count);
}