//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_LOG_ENTRIES 100

typedef struct LogEntry {
    time_t timestamp;
    char message[MAX_LOG_SIZE];
} LogEntry;

typedef struct Log {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

// Function Prototype Declarations
void log_message(Log* log, const char* message);
void print_log(const Log* log);
void save_log_to_file(const Log* log, const char* filename);
void load_log_from_file(Log* log, const char* filename);
void clear_log(Log* log);

int main() {
    Log applicationLog = { .count = 0 };
    char filename[] = "application_log.txt";

    // Simulating log entries
    log_message(&applicationLog, "Application started.");
    log_message(&applicationLog, "Performing initial setup.");
    log_message(&applicationLog, "Setup completed successfully.");
    
    // Output the log entries to the console
    printf("Current Log:\n");
    print_log(&applicationLog);
    
    // Save the log to a file
    save_log_to_file(&applicationLog, filename);
    
    // Simulating log entries after saving
    log_message(&applicationLog, "Processing user input.");
    log_message(&applicationLog, "User input processed successfully.");
    
    // Output the updated log to console
    printf("\nUpdated Log:\n");
    print_log(&applicationLog);
    
    // Load log from a file
    clear_log(&applicationLog);
    load_log_from_file(&applicationLog, filename);
    
    // Output the loaded log to the console
    printf("\nLoaded Log from File:\n");
    print_log(&applicationLog);
    
    return 0;
}

void log_message(Log* log, const char* message) {
    if (log->count < MAX_LOG_ENTRIES) {
        log->entries[log->count].timestamp = time(NULL);
        snprintf(log->entries[log->count].message, MAX_LOG_SIZE, "%s", message);
        log->count++;
    } else {
        printf("Log limit reached. Cannot add new message: %s\n", message);
    }
}

void print_log(const Log* log) {
    for (int i = 0; i < log->count; i++) {
        char buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&log->entries[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] %s\n", buffer, log->entries[i].message);
    }
}

void save_log_to_file(const Log* log, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file for writing");
        return;
    }
    
    for (int i = 0; i < log->count; i++) {
        char buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&log->entries[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] %s\n", buffer, log->entries[i].message);
    }
    
    fclose(file);
}

void load_log_from_file(Log* log, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file for reading");
        return;
    }
    
    char line[MAX_LOG_SIZE];
    while (fgets(line, sizeof(line), file) && log->count < MAX_LOG_ENTRIES) {
        char* timestamp = strtok(line, "] ");
        char* message = strtok(NULL, "\n");
        
        if (timestamp && message) {
            struct tm tm_info;
            strptime(timestamp + 1, "%Y-%m-%d %H:%M:%S", &tm_info);
            log->entries[log->count].timestamp = mktime(&tm_info);
            strcpy(log->entries[log->count].message, message);
            log->count++;
        }
    }
    
    fclose(file);
}

void clear_log(Log* log) {
    log->count = 0;
}