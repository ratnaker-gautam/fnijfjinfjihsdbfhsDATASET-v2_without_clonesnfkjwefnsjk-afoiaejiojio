//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>

#define LOG_FILE "event.log"
#define MAX_LOG_SIZE (1024 * 1024) // 1 MB
#define MAX_EVENT_SIZE 1024

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} LogEvent;

FILE *logFile;
char logBuffer[MAX_LOG_SIZE];
int logBufferSize;

void initLog() {
    logFile = fopen(LOG_FILE, "a");
    if (logFile == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }
    logBufferSize = 0;
}

void closeLog() {
    if (logFile!= NULL) {
        fclose(logFile);
    }
}

void logEvent(const char *event) {
    LogEvent logEntry;
    strncpy(logEntry.event, event, MAX_EVENT_SIZE - 1);
    logEntry.event[MAX_EVENT_SIZE - 1] = '\0';
    time_t now = time(NULL);
    strftime(logEntry.event + strlen(event), MAX_EVENT_SIZE - strlen(event), " [%Y-%m-%d %H:%M:%S]", localtime(&now));
    logEntry.timestamp = now;

    if (logBufferSize + sizeof(LogEvent) >= MAX_LOG_SIZE) {
        fwrite(logBuffer, 1, logBufferSize, logFile);
        logBufferSize = 0;
    }

    memcpy(logBuffer + logBufferSize, &logEntry, sizeof(LogEvent));
    logBufferSize += sizeof(LogEvent);
}

int main() {
    initLog();

    logEvent("Program started");

    sleep(3);

    logEvent("Some event occurred");

    sleep(2);

    logEvent("Another event occurred");

    closeLog();

    return 0;
}