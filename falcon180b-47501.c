//Falcon-180B DATASET v1.0 Category: System event logger ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char message[MAX_LINE_LENGTH];
    time_t timestamp;
} LogEntry;

typedef struct {
    int numEntries;
    LogEntry entries[MAX_LOG_ENTRIES];
} Log;

void logInit(Log* log) {
    log->numEntries = 0;
}

void logAdd(Log* log, const char* message) {
    time_t now = time(NULL);
    strftime(log->entries[log->numEntries].message, MAX_LINE_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(log->entries[log->numEntries].message, " ");
    strcat(log->entries[log->numEntries].message, message);
    log->numEntries++;
}

void logPrint(Log* log) {
    for (int i = 0; i < log->numEntries; i++) {
        printf("%s\n", log->entries[i].message);
    }
}

int main() {
    Log log;
    logInit(&log);

    logAdd(&log, "Starting program...");

    // Your program code here

    logAdd(&log, "Program finished.");

    logPrint(&log);

    return 0;
}