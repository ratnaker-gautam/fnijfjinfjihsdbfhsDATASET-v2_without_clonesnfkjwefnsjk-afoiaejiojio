//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define MAX_ENTRY_SIZE 256
#define MAX_ENTRIES 100

typedef struct {
    char timestamp[30];
    char logLevel[10];
    char message[MAX_ENTRY_SIZE];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_ENTRIES];
    int count;
} LogBook;

void initializeLogBook(LogBook *logBook) {
    logBook->count = 0;
}

void addLogEntry(LogBook *logBook, const char *timestamp, const char *logLevel, const char *message) {
    if (logBook->count < MAX_ENTRIES) {
        strcpy(logBook->entries[logBook->count].timestamp, timestamp);
        strcpy(logBook->entries[logBook->count].logLevel, logLevel);
        strcpy(logBook->entries[logBook->count].message, message);
        logBook->count++;
    } else {
        printf("LogBook is full! Cannot add more entries.\n");
    }
}

void displayLogEntries(const LogBook *logBook) {
    for (int i = 0; i < logBook->count; i++) {
        printf("[%s] [%s]: %s\n", logBook->entries[i].timestamp, logBook->entries[i].logLevel, logBook->entries[i].message);
    }
}

void filterLogLevel(const LogBook *logBook, const char *level) {
    printf("Filtering logs with level: %s\n", level);
    for (int i = 0; i < logBook->count; i++) {
        if (strcmp(logBook->entries[i].logLevel, level) == 0) {
            printf("[%s] [%s]: %s\n", logBook->entries[i].timestamp, logBook->entries[i].logLevel, logBook->entries[i].message);
        }
    }
}

void searchLogMessage(const LogBook *logBook, const char *keyword) {
    printf("Searching for logs with keyword: %s\n", keyword);
    for (int i = 0; i < logBook->count; i++) {
        if (strstr(logBook->entries[i].message, keyword) != NULL) {
            printf("[%s] [%s]: %s\n", logBook->entries[i].timestamp, logBook->entries[i].logLevel, logBook->entries[i].message);
        }
    }
}

int main() {
    LogBook logBook;
    initializeLogBook(&logBook);

    // Simulating log entries
    addLogEntry(&logBook, "2023-10-01 12:00:00", "INFO", "Investigation started.");
    addLogEntry(&logBook, "2023-10-01 12:01:00", "ERROR", "Failed to read the preliminary thesis.");
    addLogEntry(&logBook, "2023-10-01 12:02:00", "INFO", "Interview with witness began.");
    addLogEntry(&logBook, "2023-10-01 12:03:00", "DEBUG", "Analyzing the suspects' alibi.");
    addLogEntry(&logBook, "2023-10-01 12:05:00", "ERROR", "Suspect's alibi did not check out.");
    addLogEntry(&logBook, "2023-10-01 12:10:00", "INFO", "Collecting evidence from the scene.");

    printf("All Log Entries:\n");
    displayLogEntries(&logBook);
    
    printf("\nFiltering Log Level: ERROR\n");
    filterLogLevel(&logBook, "ERROR");
    
    printf("\nSearching for 'suspect':\n");
    searchLogMessage(&logBook, "suspect");

    return 0;
}