//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "system_events.log"
#define MAX_EVENT_LENGTH 256
#define MAX_LOG_LENGTH 512

typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

const char* logLevelToString(LogLevel level) {
    switch (level) {
        case INFO:    return "INFO";
        case WARNING: return "WARNING";
        case ERROR:   return "ERROR";
        default:      return "UNKNOWN";
    }
}

void logEvent(LogLevel level, const char* message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        fprintf(stderr, "Failed to open log file.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char timeString[26];
    
    strftime(timeString, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    
    char logEntry[MAX_LOG_LENGTH];
    snprintf(logEntry, sizeof(logEntry), "[%s] %s: %s\n", timeString, logLevelToString(level), message);
    
    fputs(logEntry, file);
    fclose(file);
}

void simulateEvents() {
    logEvent(INFO, "Application started.");
    
    logEvent(WARNING, "Low memory condition detected.");
    logEvent(ERROR, "Unable to open configuration file.");
    
    logEvent(INFO, "Application is running normally.");
    logEvent(ERROR, "A critical error occurred while reading input.");
    
    logEvent(INFO, "Application has shut down.");
}

int main() {
    printf("Starting event logger...\n");
    simulateEvents();
    printf("Event logging complete. Check '%s' for the log output.\n", LOG_FILE);
    return 0;
}