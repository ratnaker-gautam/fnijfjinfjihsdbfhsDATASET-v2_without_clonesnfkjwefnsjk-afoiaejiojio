//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    time_t timestamp;
    char level[10];
    char message[MAX_LOG_LINE_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void log_message(const char *level, const char *message) {
    if (logCount >= MAX_LOG_ENTRIES) {
        printf("Log entry limit reached. Cannot log more entries.\n");
        return;
    }
    logEntries[logCount].timestamp = time(NULL);
    strncpy(logEntries[logCount].level, level, sizeof(logEntries[logCount].level) - 1);
    strncpy(logEntries[logCount].message, message, sizeof(logEntries[logCount].message) - 1);
    logCount++;
}

void print_log_entry(LogEntry entry) {
    char timeStr[20];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", localtime(&entry.timestamp));
    printf("[%s] [%s]: %s\n", timeStr, entry.level, entry.message);
}

void print_all_logs() {
    printf("Printing all logs (%d entries):\n", logCount);
    for (int i = 0; i < logCount; i++) {
        print_log_entry(logEntries[i]);
    }
}

void filter_logs_by_level(const char *level) {
    printf("Filtering logs with level '%s':\n", level);
    for (int i = 0; i < logCount; i++) {
        if (strcmp(logEntries[i].level, level) == 0) {
            print_log_entry(logEntries[i]);
        }
    }
}

void save_logs_to_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing: %s\n", filename);
        return;
    }

    for (int i = 0; i < logCount; i++) {
        char timeStr[20];
        strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", localtime(&logEntries[i].timestamp));
        fprintf(file, "[%s] [%s]: %s\n", timeStr, logEntries[i].level, logEntries[i].message);
    }

    fclose(file);
    printf("Logs saved to %s\n", filename);
}

void load_logs_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading: %s\n", filename);
        return;
    }

    while (fgets(logEntries[logCount].message, sizeof(logEntries[logCount].message), file)) {
        time_t timestamp;
        char level[10], timeStr[20], message[MAX_LOG_LINE_LENGTH];

        sscanf(logEntries[logCount].message, "[%19[^]] [%9[^]]]: %[^\n]", timeStr, level, message);
        struct tm tm;
        strptime(timeStr, "%Y-%m-%d %H:%M:%S", &tm);
        timestamp = mktime(&tm);

        logEntries[logCount].timestamp = timestamp;
        strncpy(logEntries[logCount].level, level, sizeof(logEntries[logCount].level) - 1);
        logCount++;
        
        if (logCount >= MAX_LOG_ENTRIES) {
            printf("Reached log entry limit while loading from file.\n");
            break;
        }
    }

    fclose(file);
    printf("Loaded %d logs from %s\n", logCount, filename);
}

int main() {
    log_message("INFO", "Application started.");
    log_message("DEBUG", "Debugging application initialization.");
    log_message("ERROR", "Failed to load configuration.");
    log_message("INFO", "Configuration loaded successfully.");
    log_message("WARNING", "Low on memory, consider optimizing.");
  
    print_all_logs();
  
    printf("\n");
    
    filter_logs_by_level("ERROR");
    printf("\n");

    save_logs_to_file("application.log");
    
    // Clear the log for demonstration purposes
    logCount = 0;
    printf("Logs cleared.\n");
    
    load_logs_from_file("application.log");
    print_all_logs();
  
    return 0;
}