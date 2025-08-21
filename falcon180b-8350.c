//Falcon-180B DATASET v1.0 Category: System event logger ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE (1024*1024*10) // 10 MB

typedef struct {
    char event[256];
    time_t timestamp;
} LogEntry;

FILE *logFile;
int logSize = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "a");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
}

void closeLog() {
    if (logFile!= NULL) {
        fclose(logFile);
        logFile = NULL;
    }
}

void logEvent(const char *event) {
    if (logSize >= MAX_LOG_SIZE) {
        printf("Log file reached maximum size. Cannot log event.\n");
        return;
    }

    LogEntry entry;
    strncpy(entry.event, event, sizeof(entry.event));
    entry.timestamp = time(NULL);

    fwrite(&entry, sizeof(LogEntry), 1, logFile);
    fflush(logFile);

    logSize += sizeof(LogEntry);
}

int main() {
    initLog();

    logEvent("Program started");

    // Your program code here

    logEvent("Program ended");

    closeLog();

    return 0;
}