//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define LOG_BUFFER_SIZE 2048
#define MAX_LOG_LEVELS 5
#define LOG_FILE "log.txt"

// Log levels can be customized
typedef enum {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL
} LogLevel;

// Log message structure
typedef struct {
    LogLevel level;
    char message[LOG_BUFFER_SIZE];
    time_t timestamp;
} LogMessage;

// Count of log messages
int log_count = 0;

// Array to store log messages
LogMessage log_messages[LOG_BUFFER_SIZE];

// Functions for simple log operations
void log_message(LogLevel level, const char *message) {
    if (log_count < LOG_BUFFER_SIZE) {
        log_messages[log_count].level = level;
        strncpy(log_messages[log_count].message, message, LOG_BUFFER_SIZE - 1);
        log_messages[log_count].timestamp = time(NULL);
        log_count++;
    } else {
        printf("Log buffer full, could not log message!\n");
    }
}

void write_logs_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        for (int i = 0; i < log_count; i++) {
            fprintf(file, "[%ld] %d: %s\n", log_messages[i].timestamp, log_messages[i].level, log_messages[i].message);
        }
        fclose(file);
        printf("Logs written to %s\n", LOG_FILE);
        log_count = 0; // Reset count after writing
    } else {
        printf("Error opening the log file!\n");
    }
}

const char* log_level_to_string(LogLevel level) {
    switch (level) {
        case DEBUG: return "DEBUG";
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        case FATAL: return "FATAL";
        default: return "UNKNOWN";
    }
}

void filter_and_display_logs(LogLevel level) {
    printf("----- Logs of level: %s -----\n", log_level_to_string(level));
    for (int i = 0; i < log_count; i++) {
        if (log_messages[i].level == level) {
            printf("[%ld] %s: %s\n", log_messages[i].timestamp, log_level_to_string(log_messages[i].level), log_messages[i].message);
        }
    }
}

void display_all_logs() {
    printf("----- All Logs -----\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%ld] %s: %s\n", log_messages[i].timestamp, log_level_to_string(log_messages[i].level), log_messages[i].message);
    }
}

int main() {
    log_message(INFO, "Program started.");
    
    // Simulating some logged events
    log_message(DEBUG, "Initializing variables.");
    log_message(INFO, "User logged in.");
    
    log_message(WARNING, "Low disk space warning.");
    log_message(ERROR, "Failed to open configuration file.");
    
    log_message(DEBUG, "Trying to reinitialize network.");
    log_message(FATAL, "Critical error occurred, shutting down.");
    
    log_message(INFO, "Program ended normally.");
    
    // Writing logs to file
    write_logs_to_file();
    
    // Filtering logs by level
    filter_and_display_logs(INFO);
    
    // Displaying all logs
    display_all_logs();

    return 0;
}