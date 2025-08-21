//Falcon-180B DATASET v1.0 Category: System event logger ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

FILE *logFile = NULL;

void initLog() {
    logFile = fopen("event.log", "a");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }
}

void logEvent(const char *message) {
    if (logFile == NULL) {
        initLog();
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    fprintf(logFile, "%s: %s\n", timestamp, message);
    fflush(logFile);
}

int main() {
    initLog();

    for (int i = 0; i < 10; i++) {
        char message[MAX_LOG_ENTRY_LENGTH];
        sprintf(message, "Event %d occurred.", i);
        logEvent(message);
        sleep(1);
    }

    fclose(logFile);
    return 0;
}