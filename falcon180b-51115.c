//Falcon-180B DATASET v1.0 Category: System event logger ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char message[1024];
    time_t timestamp;
} LogEntry;

FILE *logFile = NULL;
int logCount = 0;

void logEvent(const char *message) {
    LogEntry entry;
    strncpy(entry.message, message, sizeof(entry.message) - 1);
    entry.message[sizeof(entry.message) - 1] = '\0';
    time(&entry.timestamp);

    if (logFile == NULL || logCount >= MAX_LOG_SIZE) {
        logFile = fopen(LOG_FILE, "w");
        if (logFile == NULL) {
            printf("Error: could not open log file\n");
            return;
        }
        logCount = 0;
    }

    fprintf(logFile, "%s - %ld\n", entry.message, entry.timestamp);
    logCount++;
}

void displayLog() {
    if (logFile == NULL) {
        printf("No events logged\n");
        return;
    }

    rewind(logFile);
    printf("Event log:\n");

    char line[1024];
    while (fgets(line, sizeof(line), logFile)) {
        printf("%s", line);
    }
}

int main() {
    logEvent("Program started");

    // Example events
    logEvent("Button clicked");
    logEvent("File opened");
    logEvent("Data saved");

    displayLog();

    fclose(logFile);
    return 0;
}