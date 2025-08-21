//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_LEN 256
#define MAX_EVENTS 100

typedef enum {
    INFO,
    WARNING,
    ERROR,
    DEBUG
} LogLevel;

const char *LogLevelStrings[] = {
    "INFO",
    "WARNING",
    "ERROR",
    "DEBUG"
};

typedef struct {
    time_t timestamp;
    LogLevel level;
    char message[MAX_LOG_LEN];
} EventLog;

typedef struct {
    EventLog events[MAX_EVENTS];
    int count;
} Logger;

void initLogger(Logger *logger) {
    logger->count = 0;
}

void logEvent(Logger *logger, LogLevel level, const char *message) {
    if (logger->count >= MAX_EVENTS) {
        fprintf(stderr, "Log is full! Unable to log more events.\n");
        return;
    }

    EventLog *log = &logger->events[logger->count++];
    log->timestamp = time(NULL);
    log->level = level;
    strncpy(log->message, message, MAX_LOG_LEN - 1);
    log->message[MAX_LOG_LEN - 1] = '\0'; // Ensure null termination

    FILE *fp = fopen(LOG_FILE, "a");
    if (fp) {
        fprintf(fp, "[%ld] [%s]: %s\n", log->timestamp, LogLevelStrings[level], log->message);
        fclose(fp);
    } else {
        fprintf(stderr, "Failed to open log file.\n");
    }
}

void printLogs(Logger *logger) {
    for (int i = 0; i < logger->count; i++) {
        EventLog *log = &logger->events[i];
        printf("[%ld] [%s]: %s\n", log->timestamp, LogLevelStrings[log->level], log->message);
    }
}

void simulateEvents(Logger *logger) {
    logEvent(logger, INFO, "System initialized.");
    sleep(1);
    logEvent(logger, DEBUG, "Debugging the system.");
    sleep(1);
    logEvent(logger, WARNING, "Low memory warning!");
    sleep(1);
    logEvent(logger, INFO, "User logged in.");
    sleep(1);
    logEvent(logger, ERROR, "Failed to open resource.");
    sleep(1);
    logEvent(logger, INFO, "System shutting down.");
}

int main() {
    Logger logger;
    initLogger(&logger);
    
    simulateEvents(&logger);
    printf("Logged Events:\n");
    printLogs(&logger);
    
    return 0;
}