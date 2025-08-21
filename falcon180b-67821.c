//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char event_type[50];
    char event_description[200];
} LogEntry;

FILE *logFile;
int numEntries = 0;

void init_log() {
    logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
}

void log_event(char *event_type, char *event_description) {
    if (numEntries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full.\n");
        return;
    }

    LogEntry entry;
    strncpy(entry.event_type, event_type, 50);
    strncpy(entry.event_description, event_description, 200);

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(entry.timestamp, 20, "%Y-%m-%d %H:%M:%S", tm);

    fprintf(logFile, "%s - %s: %s\n", entry.timestamp, entry.event_type, entry.event_description);
    numEntries++;
}

void close_log() {
    fclose(logFile);
}

int main() {
    init_log();

    log_event("Program start", "Starting program...");

    int i;
    for (i = 0; i < 10; i++) {
        log_event("Iteration", "Iteration #" + i);
    }

    log_event("Program end", "Ending program...");

    close_log();

    return 0;
}