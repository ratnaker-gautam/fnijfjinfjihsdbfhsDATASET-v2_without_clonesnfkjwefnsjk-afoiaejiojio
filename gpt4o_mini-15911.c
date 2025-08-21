//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char timestamp[20];
    char log_level[10];
    char message[MAX_LOG_LINE_LENGTH - 30];
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];
int log_count = 0;

// Function to add a log entry
void add_log_entry(const char *timestamp, const char *log_level, const char *message) {
    if (log_count < MAX_LOG_ENTRIES) {
        strcpy(log_entries[log_count].timestamp, timestamp);
        strcpy(log_entries[log_count].log_level, log_level);
        strcpy(log_entries[log_count].message, message);
        log_count++;
    } else {
        printf("Maximum log entries reached!\n");
    }
}

// Function to print all log entries
void print_log_entries() {
    printf("\n--- Log Entries ---\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%s] [%s]: %s\n", log_entries[i].timestamp, log_entries[i].log_level, log_entries[i].message);
    }
}

// Function to filter log entries by log level
void filter_log_entries(const char *level) {
    printf("\n--- Filtered Log Entries (Level: %s) ---\n", level);
    for (int i = 0; i < log_count; i++) {
        if (strcmp(log_entries[i].log_level, level) == 0) {
            printf("[%s] [%s]: %s\n", log_entries[i].timestamp, log_entries[i].log_level, log_entries[i].message);
        }
    }
}

// Function to search log entries by keyword
void search_log_entries(const char *keyword) {
    printf("\n--- Search Results for '%s' ---\n", keyword);
    for (int i = 0; i < log_count; i++) {
        if (strstr(log_entries[i].message, keyword) != NULL) {
            printf("[%s] [%s]: %s\n", log_entries[i].timestamp, log_entries[i].log_level, log_entries[i].message);
        }
    }
}

// Function to save logs to a file
void save_logs_to_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    for (int i = 0; i < log_count; i++) {
        fprintf(file, "[%s] [%s]: %s\n", log_entries[i].timestamp, log_entries[i].log_level, log_entries[i].message);
    }
    fclose(file);
    printf("Logs written to %s successfully.\n", filename);
}

// Function to load logs from a file
void load_logs_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading!\n");
        return;
    }
    while (fgets(log_entries[log_count].timestamp, sizeof(log_entries[log_count].timestamp), file) != NULL &&
           fgets(log_entries[log_count].log_level, sizeof(log_entries[log_count].log_level), file) != NULL &&
           fgets(log_entries[log_count].message, sizeof(log_entries[log_count].message), file) != NULL) {
        log_count++;
    }
    fclose(file);
    printf("Logs loaded from %s successfully. Total logs: %d\n", filename, log_count);
}

int main() {
    // Sample Logs
    add_log_entry("2023-10-01 01:00", "INFO", "System started.");
    add_log_entry("2023-10-01 01:05", "WARNING", "Low memory warning.");
    add_log_entry("2023-10-01 01:10", "ERROR", "Failed to open configuration file.");
    add_log_entry("2023-10-01 01:15", "INFO", "Configuration loaded successfully.");
    
    // Print all logs
    print_log_entries();
    
    // Filter logs by level
    filter_log_entries("INFO");
    
    // Search logs for a keyword
    search_log_entries("error");
    
    // Save logs to file
    save_logs_to_file("logs.txt");
    
    // Load logs from file
    load_logs_from_file("logs.txt");
    
    return 0;
}