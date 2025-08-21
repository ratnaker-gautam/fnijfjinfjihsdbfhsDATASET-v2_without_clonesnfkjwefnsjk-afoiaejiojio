//Falcon-180B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 100

typedef struct {
    char message[256];
    time_t timestamp;
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int numEntries;
} Log;

void initLog(Log* log) {
    log->numEntries = 0;
}

int addLogEntry(Log* log, const char* message) {
    if (log->numEntries >= MAX_LOG_ENTRIES) {
        return -1;
    }
    strncpy(log->entries[log->numEntries].message, message, 255);
    log->entries[log->numEntries].timestamp = time(NULL);
    log->numEntries++;
    return 0;
}

int printLog(Log* log) {
    for (int i = 0; i < log->numEntries; i++) {
        printf("%s - %s\n", ctime(&log->entries[i].timestamp), log->entries[i].message);
    }
    return 0;
}

int main() {
    Log log;
    initLog(&log);

    addLogEntry(&log, "Program started");

    int num = 0;
    while (num < 10) {
        printf("Logging message %d...\n", num);
        addLogEntry(&log, "Message ");
        num++;
    }

    printLog(&log);

    return 0;
}