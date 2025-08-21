//Falcon-180B DATASET v1.0 Category: System event logger ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} LogEntry;

FILE *logFile;
char logFileName[50] = "event.log";
int logFileSize = 0;

void initializeLog() {
    logFile = fopen(logFileName, "w");
    if (logFile == NULL) {
        printf("Error initializing log file.\n");
        exit(1);
    }
}

void writeLogEntry(LogEntry entry) {
    fprintf(logFile, "%s - %s\n", ctime(&entry.timestamp), entry.event);
    logFileSize += strlen(entry.event) + 50; // 50 for timestamp and newline character
}

void closeLog() {
    fclose(logFile);
}

int main() {
    initializeLog();

    // Example events
    LogEntry event1 = {"Program started", time(NULL)};
    LogEntry event2 = {"User logged in", time(NULL)};
    LogEntry event3 = {"File saved", time(NULL)};

    writeLogEntry(event1);
    writeLogEntry(event2);
    writeLogEntry(event3);

    closeLog();

    return 0;
}