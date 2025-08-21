//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 64

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} Event;

FILE *logFile;
int eventCount = 0;

void initLog() {
    logFile = fopen("event.log", "w");
    if (logFile == NULL) {
        printf("Error: could not create log file.\n");
        exit(EXIT_FAILURE);
    }
}

void closeLog() {
    fclose(logFile);
}

void logEvent(const char *event) {
    if (eventCount >= MAX_EVENTS) {
        printf("Error: maximum number of events reached.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    fprintf(logFile, "%s - %s\n", timestamp, event);
    eventCount++;
}

int main() {
    initLog();

    logEvent("Program started");

    // Your program code goes here

    logEvent("Program ended");

    closeLog();
    return 0;
}