//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "eventlog.txt"
#define MAX_LOG_SIZE 1024
#define TIMESTAMP_SIZE 20
#define EVENT_TYPE_COUNT 4

typedef enum {
    INFO,
    WARNING,
    ERROR,
    DEBUG
} EventType;

const char *eventTypeStrings[] = {
    "INFO",
    "WARNING",
    "ERROR",
    "DEBUG"
};

typedef struct {
    EventType type;
    char message[256];
    time_t timestamp;
} LogEvent;

void currentTimestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void logEvent(const char *message, EventType type) {
    LogEvent event;
    event.type = type;
    strncpy(event.message, message, sizeof(event.message) - 1);
    event.message[sizeof(event.message) - 1] = '\0'; // Ensure null termination
    event.timestamp = time(NULL);

    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        char timestamp[TIMESTAMP_SIZE];
        currentTimestamp(timestamp, sizeof(timestamp));
        fprintf(file, "[%s] [%s] %s\n", timestamp, eventTypeStrings[type], event.message);
        fclose(file);
    } else {
        fprintf(stderr, "Failed to open log file: %s\n", LOG_FILE);
    }
}

void configureLogger() {
    // Placeholder for logger configuration settings
    printf("Logger configuration settings have been initialized.\n");
    // Add additional configuration options here if desired
}

void flushLog() {
    FILE *file = fopen(LOG_FILE, "w");
    if (file != NULL) {
        fclose(file);
        printf("Log file flushed successfully.\n");
    } else {
        fprintf(stderr, "Failed to flush log file: %s\n", LOG_FILE);
    }
}

void printLog() {
    char line[MAX_LOG_SIZE];
    FILE *file = fopen(LOG_FILE, "r");
    if (file != NULL) {
        printf("----- Event Log -----\n");
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
        printf("---------------------\n");
    } else {
        fprintf(stderr, "Failed to open log file for reading: %s\n", LOG_FILE);
    }
}

int main(int argc, char *argv[]) {
    configureLogger(); // Configuring the logger at the start

    // Example usage
    logEvent("Application started", INFO);
    
    if (argc > 1) {
        logEvent("Application was started with command line arguments", DEBUG);
    } else {
        logEvent("No command line arguments provided", WARNING);
    }

    logEvent("Simulating an event", INFO);

    // Simulating an error event
    int simulatedError = 1; // This is just a placeholder
    if (simulatedError) {
        logEvent("An error occurred", ERROR);
    }

    logEvent("Application finished executing", INFO);
    
    // Flush log and print it to console
    flushLog();
    printLog();
    
    return 0;
}