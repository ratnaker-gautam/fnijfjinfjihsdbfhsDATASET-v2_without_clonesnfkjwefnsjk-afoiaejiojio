//Falcon-180B DATASET v1.0 Category: System event logger ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024

typedef struct {
    char message[MAX_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

FILE* logFile;

void initLog() {
    logFile = fopen("event_log.txt", "a");
    if (logFile == NULL) {
        printf("Error: could not open log file\n");
        exit(1);
    }
}

void logEntry(const char* message) {
    LogEntry entry;
    strncpy(entry.message, message, MAX_ENTRY_LENGTH);
    entry.timestamp = time(NULL);

    fprintf(logFile, "%.19s - %s\n", ctime(&entry.timestamp), entry.message);
    fflush(logFile);
}

void closeLog() {
    if (logFile!= NULL) {
        fclose(logFile);
    }
}

int main() {
    int i;
    char buffer[MAX_ENTRY_LENGTH];

    initLog();

    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("Enter event message %d: ", i+1);
        fgets(buffer, MAX_ENTRY_LENGTH, stdin);
        logEntry(buffer);
    }

    closeLog();

    return 0;
}