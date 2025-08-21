//Falcon-180B DATASET v1.0 Category: System event logger ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 64

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} Event;

int main() {
    FILE *logFile;
    char logFileName[100];
    time_t currentTime;
    int eventCount = 0;
    Event events[MAX_EVENTS];

    strcpy(logFileName, "event.log");
    logFile = fopen(logFileName, "w");

    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    currentTime = time(NULL);
    strftime(events[eventCount].event, EVENT_SIZE, "Logger started at %X", currentTime);
    events[eventCount].timestamp = currentTime;
    eventCount++;

    while (1) {
        printf("Enter an event (or type 'exit' to quit):\n");
        fgets(events[eventCount].event, EVENT_SIZE, stdin);

        if (strcmp(events[eventCount].event, "exit") == 0) {
            break;
        }

        currentTime = time(NULL);
        strftime(events[eventCount].event + strlen(events[eventCount].event), EVENT_SIZE - strlen(events[eventCount].event), " %X", currentTime);
        events[eventCount].timestamp = currentTime;
        eventCount++;

        if (eventCount >= MAX_EVENTS) {
            printf("Error: maximum number of events reached.\n");
            exit(1);
        }
    }

    fclose(logFile);
    logFile = fopen(logFileName, "a");

    for (int i = 0; i < eventCount; i++) {
        fprintf(logFile, "%s\n", events[i].event);
    }

    fclose(logFile);

    return 0;
}