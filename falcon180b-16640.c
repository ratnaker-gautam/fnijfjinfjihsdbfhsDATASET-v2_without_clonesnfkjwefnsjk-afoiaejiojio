//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 10000

typedef struct {
    char message[MAX_LOG_SIZE];
    time_t timestamp;
} LogEntry;

typedef struct {
    int numEntries;
    LogEntry entries[MAX_LOG_ENTRIES];
} Log;

void initLog(Log *log) {
    log->numEntries = 0;
}

int addLogEntry(Log *log, char *message) {
    if (log->numEntries >= MAX_LOG_ENTRIES) {
        return 0;
    }

    strncpy(log->entries[log->numEntries].message, message, MAX_LOG_SIZE);
    log->entries[log->numEntries].timestamp = time(NULL);
    log->numEntries++;

    return 1;
}

void printLog(Log *log) {
    for (int i = 0; i < log->numEntries; i++) {
        printf("%s (%ld)\n", log->entries[i].message, log->entries[i].timestamp);
    }
}

int main() {
    Log log;
    initLog(&log);

    addLogEntry(&log, "Program started");

    for (int i = 0; i < 10; i++) {
        char message[50];
        sprintf(message, "Entry %d", i);
        addLogEntry(&log, message);
        sleep(1);
    }

    printLog(&log);

    return 0;
}