//Falcon-180B DATASET v1.0 Category: System event logger ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 512

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

FILE *logFile;
int logEntryCount = 0;

void initLogger() {
    logFile = fopen("event_log.txt", "w");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
}

void logEvent(const char *message) {
    if (logEntryCount >= MAX_LOG_ENTRIES) {
        printf("Log is full. Cannot log event.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    LogEntry entry = {
       .message = message,
       .timestamp = now
    };

    fprintf(logFile, "%s - %s\n", timestamp, message);
    logEntryCount++;
}

void closeLogger() {
    fclose(logFile);
}

int main() {
    initLogger();

    logEvent("Program started");

    for (int i = 0; i < 10; i++) {
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "Iteration %d", i);
        logEvent(buffer);
        sleep(1);
    }

    logEvent("Program ended");
    closeLogger();

    return 0;
}