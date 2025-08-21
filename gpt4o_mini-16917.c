//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "system_event_log.txt"
#define BUFFER_SIZE 256

// Enumeration for log levels
typedef enum {
    INFO,
    WARNING,
    ERROR,
    CRITICAL
} LogLevel;

// Function prototypes
void log_event(LogLevel level, const char *message);
const char* get_log_level_string(LogLevel level);
void get_current_time(char *buffer, size_t buffer_size);

int main() {
    // Sample events to log
    log_event(INFO, "System started.");
    sleep(1);
    log_event(WARNING, "Low disk space on /.");
    sleep(1);
    log_event(ERROR, "Failed to open configuration file.");
    sleep(1);
    log_event(CRITICAL, "System crash imminent! Immediate action required.");
    sleep(1);
    log_event(INFO, "System shutdown initiated.");
    
    return 0;
}

// Function to log events to a file
void log_event(LogLevel level, const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        fprintf(stderr, "Error opening log file!\n");
        return;
    }

    char time_buffer[BUFFER_SIZE];
    get_current_time(time_buffer, sizeof(time_buffer));

    fprintf(file, "[%s] [%s] %s\n", time_buffer, get_log_level_string(level), message);
    fclose(file);
}

// Utility to convert log level enum to string
const char* get_log_level_string(LogLevel level) {
    switch (level) {
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        case CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

// Utility to get current time in a formatted string
void get_current_time(char *buffer, size_t buffer_size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, buffer_size, "%Y-%m-%d %H:%M:%S", tm_info);
}