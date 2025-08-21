//Falcon-180B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

typedef struct {
    char type[EVENT_SIZE];
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

FILE *eventLog;

void logEvent(char *eventType, char *eventMessage) {
    Event newEvent;
    strncpy(newEvent.type, eventType, EVENT_SIZE);
    strncpy(newEvent.message, eventMessage, EVENT_SIZE);
    newEvent.timestamp = time(NULL);

    if (eventLog == NULL) {
        eventLog = fopen("eventLog.txt", "w");
    }

    if (eventLog!= NULL) {
        fprintf(eventLog, "%s - %s\n", newEvent.type, newEvent.message);
        fclose(eventLog);
    }
}

void readEventLog() {
    if (eventLog!= NULL) {
        fclose(eventLog);
    }

    eventLog = fopen("eventLog.txt", "r");

    if (eventLog!= NULL) {
        char line[EVENT_SIZE * 2];
        while (fgets(line, EVENT_SIZE * 2, eventLog)!= NULL) {
            printf("%s", line);
        }
        fclose(eventLog);
    }
}

int main() {
    eventLog = NULL;

    logEvent("Program started", "Starting the program...");

    int i;
    for (i = 0; i < 10; i++) {
        logEvent("Loop", "Looping...");
    }

    logEvent("Program ended", "Ending the program...");

    readEventLog();

    return 0;
}