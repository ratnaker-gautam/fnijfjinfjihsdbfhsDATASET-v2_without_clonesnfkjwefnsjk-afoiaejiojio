//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "system_events.log"
#define MAX_EVENT_LENGTH 256
#define MAX_LINE_LENGTH 512

typedef enum {
    INFO,
    WARNING,
    ERROR
} EventType;

const char *eventTypeToString(EventType type) {
    switch (type) {
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

void logEvent(EventType type, const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    char timeBuffer[20];
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", local);

    char logMessage[MAX_LINE_LENGTH];
    snprintf(logMessage, sizeof(logMessage), "[%s] [%s] %s\n", timeBuffer, eventTypeToString(type), message);
    
    fputs(logMessage, file);
    fclose(file);
}

void simulateSystemEvents() {
    logEvent(INFO, "System started successfully.");
    logEvent(WARNING, "Low disk space warning issued.");
    logEvent(ERROR, "Failed to open configuration file.");
    logEvent(INFO, "Scheduled backup completed.");
    logEvent(WARNING, "Memory usage is above normal.");
    logEvent(INFO, "User logged in: admin.");
    logEvent(ERROR, "Unhandled exception occurred in module X.");
    logEvent(INFO, "System shutting down gracefully.");
}

void readLog() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Failed to read log file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    printf("=== Event Log ===\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    printf("🏁 Starting System Event Logger! 🏁\n");
    
    // Simulating system events
    simulateSystemEvents();
    
    // Read and display the log
    readLog();
    
    printf("🎉 Event logging completed! 🎉\n");

    return 0;
}