//Falcon-180B DATASET v1.0 Category: System event logger ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000

typedef struct {
    char event[100];
    time_t timestamp;
} LogEntry;

FILE *logFile = NULL;
int logSize = 0;

void initLog() {
    logFile = fopen("event.log", "w");
    if (logFile == NULL) {
        printf("Error creating log file\n");
        exit(1);
    }
}

void logEvent(const char *event) {
    if (logSize >= MAX_LOG_SIZE) {
        printf("Log is full, oldest entry removed\n");
        removeFirstLogEntry();
    }

    LogEntry entry = {
       .event = event,
       .timestamp = time(NULL)
    };

    fprintf(logFile, "%s - %ld\n", entry.event, entry.timestamp);
    fflush(logFile);

    logSize++;
}

void removeFirstLogEntry() {
    fseek(logFile, 0, SEEK_SET);
    rewind(logFile);

    char buffer[1024];
    fgets(buffer, sizeof(buffer), logFile);
    logSize--;
}

int main() {
    initLog();

    srand(time(NULL));

    int randomEventType = rand() % 5;

    switch (randomEventType) {
        case 0:
            logEvent("System started");
            break;
        case 1:
            logEvent("User logged in");
            break;
        case 2:
            logEvent("File created");
            break;
        case 3:
            logEvent("File deleted");
            break;
        case 4:
            logEvent("System shutdown");
            break;
    }

    fclose(logFile);

    return 0;
}