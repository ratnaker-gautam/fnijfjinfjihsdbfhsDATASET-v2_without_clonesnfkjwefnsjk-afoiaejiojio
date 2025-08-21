//Falcon-180B DATASET v1.0 Category: System event logger ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char event[50];
} LogEntry;

FILE *logFile;
int logSize = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "a+");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
}

void writeLog(LogEntry entry) {
    fprintf(logFile, "%s - %s\n", ctime(&entry.timestamp), entry.event);
}

void closeLog() {
    fclose(logFile);
}

void logEvent(char *event) {
    if (logSize >= MAX_LOG_SIZE) {
        printf("Log is full. Cannot log event: %s\n", event);
        return;
    }

    time_t now = time(NULL);
    LogEntry entry = {now, event};
    writeLog(entry);
    logSize++;
}

int main() {
    initLog();

    while (1) {
        char input[100];
        printf("Enter an event to log: ");
        fgets(input, sizeof(input), stdin);

        char *event = strtok(input, "\n");
        if (event == NULL) {
            continue;
        }

        logEvent(event);
    }

    closeLog();
    return 0;
}