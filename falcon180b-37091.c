//Falcon-180B DATASET v1.0 Category: System event logger ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE 10000 // Max size of the log file in bytes

typedef struct {
    time_t timestamp;
    char message[256];
} LogEntry;

FILE *logFile;
int logSize = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
}

void logEvent(const char *message) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    LogEntry entry = {
       .timestamp = now,
       .message = message
    };

    if (logSize >= MAX_LOG_SIZE) {
        fclose(logFile);
        logFile = fopen(LOG_FILE, "w");
        logSize = 0;
    }

    fprintf(logFile, "%s: %s\n", timestamp, entry.message);
    logSize += strlen(entry.message) + 1;
}

int main() {
    initLog();

    for (int i = 0; i < 50; i++) {
        char message[80];
        sprintf(message, "Event #%d", i);
        logEvent(message);
        sleep(1);
    }

    fclose(logFile);
    return 0;
}