//Falcon-180B DATASET v1.0 Category: System event logger ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

FILE *logFile;
char logFilePath[256];
int numEvents = 0;

void openLogFile() {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(logFilePath, 256, "system_log_%Y%m%d_%H%M%S.txt", tm);
    
    logFile = fopen(logFilePath, "w");
    if (logFile == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
}

void closeLogFile() {
    fclose(logFile);
}

void logEvent(const char *message) {
    if (numEvents >= MAX_EVENTS) {
        printf("Warning: Event log is full.\n");
        return;
    }

    Event event;
    strncpy(event.message, message, EVENT_SIZE - 1);
    event.message[EVENT_SIZE - 1] = '\0';
    event.timestamp = time(NULL);

    fprintf(logFile, "%s - %ld\n", event.message, event.timestamp);
    numEvents++;
}

int main() {
    openLogFile();

    logEvent("System started.");

    sleep(5);

    logEvent("Process created.");

    sleep(10);

    logEvent("Process terminated.");

    closeLogFile();

    return 0;
}