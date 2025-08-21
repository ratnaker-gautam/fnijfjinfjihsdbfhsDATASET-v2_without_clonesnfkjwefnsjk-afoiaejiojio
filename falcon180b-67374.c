//Falcon-180B DATASET v1.0 Category: System event logger ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_EVENTS 1000
#define EVENT_BUFFER_SIZE 1024

typedef struct {
    char* message;
    time_t timestamp;
} Event;

int main() {
    FILE* logFile = fopen("event_log.txt", "w");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    Event events[MAX_EVENTS];
    int numEvents = 0;

    char inputBuffer[EVENT_BUFFER_SIZE];
    while (fgets(inputBuffer, EVENT_BUFFER_SIZE, stdin)!= NULL) {
        char* message = strtok(inputBuffer, " ");
        if (message == NULL) {
            continue;
        }

        time_t timestamp = time(NULL);
        Event newEvent = {.message = strdup(message),.timestamp = timestamp};

        if (numEvents >= MAX_EVENTS) {
            printf("Warning: log buffer full, dropping event.\n");
            continue;
        }

        events[numEvents++] = newEvent;
    }

    fclose(logFile);
    logFile = fopen("event_log.txt", "a");

    for (int i = 0; i < numEvents; i++) {
        fprintf(logFile, "%s %ld\n", events[i].message, events[i].timestamp);
    }

    fclose(logFile);

    return 0;
}