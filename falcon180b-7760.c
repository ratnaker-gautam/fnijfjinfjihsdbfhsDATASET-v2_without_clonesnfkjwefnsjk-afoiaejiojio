//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRY_SIZE 256

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
} LogEntry;

FILE* logFile;
int logSize = 0;

void openLogFile() {
    logFile = fopen("event.log", "a+");
    if (logFile == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
}

void closeLogFile() {
    fclose(logFile);
}

void writeLogEntry(LogEntry entry) {
    if (logSize >= MAX_LOG_SIZE) {
        printf("Warning: Log file reached maximum size. Oldest entry will be overwritten.\n");
        rewind(logFile);
        ftruncate(fileno(logFile), 0);
        logSize = 0;
    }

    fprintf(logFile, "%s - %s\n", ctime(&entry.timestamp), entry.message);
    logSize++;
}

void logMessage(const char* message) {
    LogEntry entry;
    strncpy(entry.message, message, MAX_LOG_ENTRY_SIZE - 1);
    entry.message[MAX_LOG_ENTRY_SIZE - 1] = '\0';
    time(&entry.timestamp);

    writeLogEntry(entry);
}

int main() {
    openLogFile();

    atexit(closeLogFile);

    for (int i = 0; i < 10; i++) {
        logMessage("This is a test log message.");
        sleep(1);
    }

    return 0;
}