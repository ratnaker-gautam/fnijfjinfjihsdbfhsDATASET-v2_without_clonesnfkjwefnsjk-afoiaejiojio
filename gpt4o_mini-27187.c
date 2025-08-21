//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

/* Define a constant for maximum log entries */
#define MAX_LOG_ENTRIES 1000
#define LOG_LINE_LENGTH 256

/* Struct to hold individual log entries */
typedef struct {
    char timestamp[20];
    char level[10];
    char message[LOG_LINE_LENGTH];
} LogEntry;

/* Global variable to keep track of log entries */
LogEntry log_entries[MAX_LOG_ENTRIES];
int log_count = 0;

void add_log_entry(const char *level, const char *message) {
    if (log_count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Log entry limit reached! Discarding oldest entry.\n");
        for (int i = 0; i < log_count - 1; i++) {
            log_entries[i] = log_entries[i + 1];
        }
        log_count--;
    }

    // Create the new log entry
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(log_entries[log_count].timestamp, sizeof(log_entries[log_count].timestamp), "%Y-%m-%d %H:%M:%S", t);
    strncpy(log_entries[log_count].level, level, sizeof(log_entries[log_count].level) - 1);
    strncpy(log_entries[log_count].message, message, sizeof(log_entries[log_count].message) - 1);
    
    log_count++;
}

void display_logs() {
    for (int i = 0; i < log_count; i++) {
        printf("[%s] [%s]: %s\n", log_entries[i].timestamp, log_entries[i].level, log_entries[i].message);
    }
}

void analyze_logs() {
    int info_count = 0;
    int warning_count = 0;
    int error_count = 0;

    for (int i = 0; i < log_count; i++) {
        if (strcmp(log_entries[i].level, "INFO") == 0) {
            info_count++;
        } else if (strcmp(log_entries[i].level, "WARNING") == 0) {
            warning_count++;
        } else if (strcmp(log_entries[i].level, "ERROR") == 0) {
            error_count++;
        }
    }

    printf("Log Analysis Report:\n");
    printf("---------------------\n");
    printf("Total Log Entries: %d\n", log_count);
    printf("INFO Count: %d\n", info_count);
    printf("WARNING Count: %d\n", warning_count);
    printf("ERROR Count: %d\n", error_count);
}

void paranoid_safety_check() {
    // Check for anomalies in log levels
    for (int i = 0; i < log_count; i++) {
        if (strcmp(log_entries[i].level, "ERROR") == 0) {
            printf("Warning! An ERROR was logged at: %s -> %s\n", log_entries[i].timestamp, log_entries[i].message);
        }

        if (strstr(log_entries[i].message, "failed") != NULL) {
            printf("Attention! Log entry contains 'failed': %s -> %s\n", log_entries[i].timestamp, log_entries[i].message);
        }
    }
}

void paranoid_log_check() {
    if (log_count == 0) {
        fprintf(stderr, "No log entries to analyze. This is suspicious!\n");
        exit(1);
    }
}

int main() {
    char command[LOG_LINE_LENGTH];
    
    /* Main loop for log commands */
    while (true) {
        printf("Paranoid Log Analyzer: Enter command (add, display, analyze, exit): ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            fprintf(stderr, "Error reading command\n");
            continue;
        }
        
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "add") == 0) {
            char level[10], message[LOG_LINE_LENGTH];
            printf("Enter log level (INFO, WARNING, ERROR): ");
            fgets(level, sizeof(level), stdin);
            level[strcspn(level, "\n")] = 0; // Remove trailing newline
            
            printf("Enter log message: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = 0; // Remove trailing newline
            
            if (strcmp(level, "INFO") == 0 || strcmp(level, "WARNING") == 0 || strcmp(level, "ERROR") == 0) {
                add_log_entry(level, message);
            } else {
                fprintf(stderr, "Invalid log level specified!\n");
            }

        } else if (strcmp(command, "display") == 0) {
            display_logs();

        } else if (strcmp(command, "analyze") == 0) {
            paranoid_log_check();
            analyze_logs();
            paranoid_safety_check();

        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting paranoid log analyzer. Keep watch!\n");
            break;

        } else {
            fprintf(stderr, "Unknown command!\n");
        }
    }
    
    return 0;
}