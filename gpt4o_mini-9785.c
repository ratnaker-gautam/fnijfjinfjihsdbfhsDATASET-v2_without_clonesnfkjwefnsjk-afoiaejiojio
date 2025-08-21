//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_SIZE 1024
#define MAX_LINE_LENGTH 256

typedef struct LogEntry {
    time_t timestamp;
    char level[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

typedef struct Log {
    LogEntry entries[LOG_SIZE];
    int count;
} Log;

// Function to initialize the log
void init_log(Log *log) {
    log->count = 0;
}

// Function to add an entry to the log
void add_log_entry(Log *log, const char *level, const char *message) {
    if (log->count < LOG_SIZE) {
        log->entries[log->count].timestamp = time(NULL);
        strncpy(log->entries[log->count].level, level, sizeof(log->entries[log->count].level) - 1);
        strncpy(log->entries[log->count].message, message, sizeof(log->entries[log->count].message) - 1);
        log->count++;
    } else {
        printf("Log is full, can't add more entries.\n");
    }
}

// Function to display all log entries
void display_logs(const Log *log) {
    for (int i = 0; i < log->count; i++) {
        struct tm *tm_info = localtime(&log->entries[i].timestamp);
        char time_buffer[26];
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] [%s] %s\n", time_buffer, log->entries[i].level, log->entries[i].message);
    }
}

// Function to filter log entries by level
void filter_logs_by_level(const Log *log, const char *level) {
    printf("Filtered logs for level: %s\n", level);
    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].level, level) == 0) {
            struct tm *tm_info = localtime(&log->entries[i].timestamp);
            char time_buffer[26];
            strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
            printf("[%s] [%s] %s\n", time_buffer, log->entries[i].level, log->entries[i].message);
        }
    }
}

// Function to save logs to a file
void save_logs_to_file(const Log *log, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    
    for (int i = 0; i < log->count; i++) {
        struct tm *tm_info = localtime(&log->entries[i].timestamp);
        char time_buffer[26];
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] [%s] %s\n", time_buffer, log->entries[i].level, log->entries[i].message);
    }
    
    fclose(file);
    printf("Logs saved to %s\n", filename);
}

// Main function to drive the log analysis program
int main() {
    Log log;
    init_log(&log);

    // Sample log entries
    add_log_entry(&log, "INFO", "Program started successfully.");
    add_log_entry(&log, "ERROR", "Failed to open configuration file.");
    add_log_entry(&log, "DEBUG", "Debugging module initialized.");
    add_log_entry(&log, "WARNING", "Low memory warning received.");
    add_log_entry(&log, "INFO", "Processing data...");
    add_log_entry(&log, "INFO", "Data processed successfully.");
    add_log_entry(&log, "ERROR", "Error encountered while sending data.");
    
    // Display all logs
    printf("=== All Logs ===\n");
    display_logs(&log);
    
    // Filter logs by level
    printf("\n=== Filtered Logs ===\n");
    filter_logs_by_level(&log, "ERROR");

    // Save logs to file
    save_logs_to_file(&log, "log_output.txt");
    
    return 0;
}