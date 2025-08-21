//Falcon-180B DATASET v1.0 Category: System event logger ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 10000 // maximum number of log entries
#define LOG_ENTRY_SIZE 256 // size of each log entry

typedef struct {
    char message[LOG_ENTRY_SIZE];
    time_t timestamp;
} LogEntry;

FILE *logFile;
int logSize = 0;

void initLog() {
    logFile = fopen("event.log", "w");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }
}

void logEvent(char *message) {
    if (logSize >= MAX_LOG_SIZE) {
        printf("Warning: log is full, oldest entry will be overwritten.\n");
        fseek(logFile, 0, SEEK_SET); // reset file pointer to beginning
        logSize = 0;
    }

    LogEntry entry;
    strncpy(entry.message, message, LOG_ENTRY_SIZE);
    entry.timestamp = time(NULL);

    fwrite(&entry, sizeof(LogEntry), 1, logFile);
    logSize++;

    printf("Event logged: %s\n", message);
}

void printLog() {
    if (logSize == 0) {
        printf("Log is empty.\n");
        return;
    }

    rewind(logFile);

    printf("Log:\n");
    while (logSize > 0) {
        LogEntry entry;
        fread(&entry, sizeof(LogEntry), 1, logFile);
        printf("%s (%ld)\n", entry.message, entry.timestamp);
        logSize--;
    }
}

int main() {
    initLog();

    logEvent("Program started.");
    logEvent("First event logged.");

    printLog();

    logEvent("Second event logged.");
    logEvent("Third event logged.");

    printLog();

    fclose(logFile);
    return 0;
}