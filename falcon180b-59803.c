//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event.log"
#define MAX_LOG_SIZE (1024 * 1024) // 1MB

typedef struct {
    time_t timestamp;
    char message[1024];
} LogEntry;

FILE *logFile = NULL;
int logFileSize = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "a");
    if (logFile == NULL) {
        fprintf(stderr, "Error opening log file.\n");
        exit(1);
    }
}

void writeLog(const char *message) {
    if (logFileSize >= MAX_LOG_SIZE) {
        fprintf(stderr, "Log file reached maximum size. Exiting.\n");
        fclose(logFile);
        exit(1);
    }

    LogEntry entry;
    strncpy(entry.message, message, sizeof(entry.message) - 1);
    entry.message[sizeof(entry.message) - 1] = '\0';

    time(&entry.timestamp);

    fwrite(&entry, sizeof(LogEntry), 1, logFile);
    fflush(logFile);

    logFileSize += sizeof(LogEntry);
}

void closeLog() {
    if (logFile!= NULL) {
        fclose(logFile);
        logFile = NULL;
    }
}

int main() {
    initLog();

    writeLog("Program started.");

    int paranoidMode = 1;
    while (paranoidMode) {
        paranoidMode = 0;
        writeLog("Paranoid mode activated.");
        paranoidMode = 1;
    }

    writeLog("Program exiting.");

    closeLog();

    return 0;
}