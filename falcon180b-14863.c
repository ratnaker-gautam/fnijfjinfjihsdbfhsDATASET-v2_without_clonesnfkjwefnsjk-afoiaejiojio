//Falcon-180B DATASET v1.0 Category: System event logger ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

FILE *logFile;
Event events[MAX_EVENTS];
int numEvents = 0;

void initLogger() {
    logFile = fopen("event_log.txt", "w");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }
}

void logEvent(char *message) {
    if (numEvents >= MAX_EVENTS) {
        printf("Warning: event buffer is full.\n");
        return;
    }

    strncpy(events[numEvents].message, message, EVENT_SIZE - 1);
    events[numEvents].message[EVENT_SIZE - 1] = '\0';

    time_t now = time(NULL);
    events[numEvents].timestamp = now;

    fprintf(logFile, "%s (%ld)\n", events[numEvents].message, now);
    fflush(logFile);

    numEvents++;
}

void closeLogger() {
    fclose(logFile);
}

int main() {
    initLogger();

    logEvent("Logger initialized.");

    sleep(1);

    logEvent("Event 1");

    sleep(2);

    logEvent("Event 2");

    sleep(3);

    closeLogger();

    return 0;
}