//Falcon-180B DATASET v1.0 Category: System event logger ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRY_SIZE 256

typedef struct {
    char event[MAX_LOG_ENTRY_SIZE];
    time_t timestamp;
} LogEntry;

typedef struct {
    LogEntry log[MAX_LOG_SIZE];
    int currentIndex;
} EventLogger;

EventLogger* createLogger() {
    EventLogger* logger = (EventLogger*) malloc(sizeof(EventLogger));
    if (logger == NULL) {
        printf("Error: Failed to create logger\n");
        exit(1);
    }

    logger->currentIndex = 0;
    return logger;
}

void logEvent(EventLogger* logger, char* event) {
    if (logger->currentIndex >= MAX_LOG_SIZE) {
        printf("Error: Logger is full\n");
        return;
    }

    strncpy(logger->log[logger->currentIndex].event, event, MAX_LOG_ENTRY_SIZE);
    logger->log[logger->currentIndex].timestamp = time(NULL);
    logger->currentIndex++;
}

void printLog(EventLogger* logger) {
    printf("=== Event Log ===\n");
    for (int i = 0; i < logger->currentIndex; i++) {
        printf("%s - %s\n", logger->log[i].event, ctime(&logger->log[i].timestamp));
    }
}

int main() {
    EventLogger* logger = createLogger();

    logEvent(logger, "Program started");
    logEvent(logger, "First event logged");
    logEvent(logger, "Second event logged");

    printLog(logger);

    logEvent(logger, "Third event logged");
    logEvent(logger, "Fourth event logged");

    printLog(logger);

    return 0;
}