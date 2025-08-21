//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LOG_LENGTH 1024
#define MAX_LOG_ENTRIES 100
#define LOG_FILENAME "example_log.txt"

// Structure to hold log entries
typedef struct {
    char timestamp[20];
    char level[10];
    char message[MAX_LOG_LENGTH];
} LogEntry;

// Array to hold the log entries
LogEntry log_entries[MAX_LOG_ENTRIES];
int log_count = 0;

// Function to load logs from a file
void load_logs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if(!file) {
        fprintf(stderr, "Could not open log file: %s\n", filename);
        return;
    }

    while (fscanf(file, "%19s %9s %[^\n]", log_entries[log_count].timestamp, log_entries[log_count].level, log_entries[log_count].message) != EOF) {
        log_count++;
    }

    fclose(file);
}

// Function to display all logs
void display_logs() {
    printf("\nAll Log Entries:\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%s] [%s] %s\n", log_entries[i].timestamp, log_entries[i].level, log_entries[i].message);
    }
}

// Function to filter logs by level
void filter_logs(const char *level) {
    printf("\nFiltered Log Entries (Level: %s):\n", level);
    for (int i = 0; i < log_count; i++) {
        if (strcmp(log_entries[i].level, level) == 0) {
            printf("[%s] [%s] %s\n", log_entries[i].timestamp, log_entries[i].level, log_entries[i].message);
        }
    }
}

// Function to save logs to a file
void save_logs(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Could not open file to save logs: %s\n", filename);
        return;
    }

    for (int i = 0; i < log_count; i++) {
        fprintf(file, "%s %s %s\n", log_entries[i].timestamp, log_entries[i].level, log_entries[i].message);
    }

    fclose(file);
}

// Function to simulate log generation
void generate_logs() {
    const char *levels[] = {"INFO", "WARNING", "ERROR", "DEBUG"};
    char *messages[] = {
        "System initialized successfully.",
        "User logged in.",
        "Disk space running low.",
        "Unhandled exception occurred.",
        "Debugging user configuration.",
    };

    for (int i = 0; i < 10; i++) {
        snprintf(log_entries[i].timestamp, sizeof(log_entries[i].timestamp), "2023-10-0%d", i % 10 + 1);
        strcpy(log_entries[i].level, levels[i % 4]);
        strcpy(log_entries[i].message, messages[i % 5]);
        log_count++;
    }
}

// Main function
int main() {
    char command[20];
    generate_logs(); // Generate some example logs

    // Save the logs to a file
    save_logs(LOG_FILENAME);
    
    // Load logs from the file
    load_logs(LOG_FILENAME);

    // Enter command loop
    while (true) {
        printf("\nEnter command (display, filter [LEVEL], exit): ");
        scanf("%s", command);

        if (strcmp(command, "display") == 0) {
            display_logs();
        } else if (strcmp(command, "filter") == 0) {
            char level[10];
            scanf("%s", level);
            filter_logs(level);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}