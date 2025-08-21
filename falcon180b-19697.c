//Falcon-180B DATASET v1.0 Category: System event logger ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "system_event_log.txt"
#define MAX_LOG_SIZE 10000
#define LOG_ENTRY_SIZE 256

typedef struct {
    time_t timestamp;
    char message[LOG_ENTRY_SIZE];
} LogEntry;

FILE *logFile = NULL;
LogEntry logEntries[MAX_LOG_SIZE];
int logIndex = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        fprintf(stderr, "Error: Could not open log file.\n");
        exit(1);
    }

    memset(logEntries, 0, sizeof(logEntries));
    logIndex = 0;
}

void logEvent(const char *message) {
    time_t now = time(NULL);
    strncpy(logEntries[logIndex].message, message, LOG_ENTRY_SIZE - 1);
    logEntries[logIndex].timestamp = now;

    logIndex++;
    if (logIndex >= MAX_LOG_SIZE) {
        logIndex = 0;
    }

    fseek(logFile, 0, SEEK_SET);
    for (int i = 0; i < MAX_LOG_SIZE; i++) {
        if (logEntries[i].timestamp > 0) {
            fprintf(logFile, "%ld: %s\n", logEntries[i].timestamp, logEntries[i].message);
        }
    }
}

void closeLog() {
    fclose(logFile);
}

int main() {
    initLog();

    logEvent("System started.");
    sleep(1);
    logEvent("User logged in.");
    sleep(1);
    logEvent("File opened.");
    sleep(1);
    logEvent("File saved.");
    sleep(1);
    logEvent("File deleted.");
    sleep(1);
    logEvent("System shutdown.");

    closeLog();

    return 0;
}