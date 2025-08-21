//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define TIMESTAMP_SIZE 20

typedef struct LogEntry {
    char timestamp[TIMESTAMP_SIZE];
    char level[10];
    char message[MAX_LOG_SIZE];
    struct LogEntry *next;
} LogEntry;

typedef struct Logger {
    LogEntry *head;
} Logger;

void initLogger(Logger *logger) {
    logger->head = NULL;
}

void addEntry(Logger *logger, const char *level, const char *message) {
    LogEntry *newEntry = (LogEntry *)malloc(sizeof(LogEntry));
    if (newEntry == NULL) {
        perror("Failed to allocate memory for log entry");
        return;
    }
    
    time_t now = time(NULL);
    strftime(newEntry->timestamp, TIMESTAMP_SIZE, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncpy(newEntry->level, level, sizeof(newEntry->level) - 1);
    strncpy(newEntry->message, message, sizeof(newEntry->message) - 1);
    
    newEntry->next = logger->head;
    logger->head = newEntry;
}

void printLogs(const Logger *logger) {
    LogEntry *current = logger->head;
    while (current != NULL) {
        printf("[%s] [%s]: %s\n", current->timestamp, current->level, current->message);
        current = current->next;
    }
}

void freeLogger(Logger *logger) {
    LogEntry *current = logger->head;
    while (current != NULL) {
        LogEntry *temp = current;
        current = current->next;
        free(temp);
    }
    logger->head = NULL;
}

void analyzeLogs(const Logger *logger, const char *level) {
    LogEntry *current = logger->head;
    int count = 0;
    while (current != NULL) {
        if (strcmp(current->level, level) == 0) {
            count++;
        }
        current = current->next;
    }
    printf("Total %s logs: %d\n", level, count);
}

int main() {
    Logger logger;
    initLogger(&logger);

    addEntry(&logger, "INFO", "Application started");
    addEntry(&logger, "DEBUG", "Loading configuration");
    addEntry(&logger, "WARNING", "Low disk space");
    addEntry(&logger, "ERROR", "Failed to open file");
    addEntry(&logger, "INFO", "User logged in");
    addEntry(&logger, "DEBUG", "Fetching user data");
    addEntry(&logger, "INFO", "User data fetched successfully");
    addEntry(&logger, "ERROR", "Network connection lost");
    addEntry(&logger, "INFO", "Application terminated");

    printf("Log entries:\n");
    printLogs(&logger);

    analyzeLogs(&logger, "INFO");
    analyzeLogs(&logger, "ERROR");

    freeLogger(&logger);
    return 0;
}