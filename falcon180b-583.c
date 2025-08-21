//Falcon-180B DATASET v1.0 Category: System event logger ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 512

// Struct to hold log entry data
typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
} LogEntry;

// Function to log an event
void logEvent(char* message) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp[32];
    strftime(timestamp, 32, "%Y-%m-%d %H:%M:%S", tm);

    printf("%s - %s\n", timestamp, message);

    // Add entry to log
    LogEntry entry = {now, message};
    addLogEntry(&entry);
}

// Function to add a log entry
void addLogEntry(LogEntry* entry) {
    FILE* logFile = fopen("event_log.txt", "a");

    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    fprintf(logFile, "%s - %s\n", ctime(&entry->timestamp), entry->message);

    fclose(logFile);
}

// Function to read the log and print entries
void printLog() {
    FILE* logFile = fopen("event_log.txt", "r");

    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    char line[MAX_LOG_ENTRY_LENGTH];
    while (fgets(line, MAX_LOG_ENTRY_LENGTH, logFile)!= NULL) {
        printf("%s", line);
    }

    fclose(logFile);
}

// Main function
int main() {
    logEvent("Program started.");

    // Simulate some events
    for (int i = 0; i < 10; i++) {
        char message[MAX_LOG_ENTRY_LENGTH];
        sprintf(message, "Event %d occurred.", i);
        logEvent(message);
    }

    printLog();

    return 0;
}