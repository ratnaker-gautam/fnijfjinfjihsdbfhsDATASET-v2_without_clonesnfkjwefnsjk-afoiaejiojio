//Falcon-180B DATASET v1.0 Category: System event logger ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

int main() {
    FILE *logFile;
    logFile = fopen("event_log.txt", "a");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    Event events[MAX_EVENTS];
    int numEvents = 0;

    char input[MAX_EVENT_LENGTH];
    while (fgets(input, MAX_EVENT_LENGTH, stdin)!= NULL) {
        if (numEvents >= MAX_EVENTS) {
            printf("Error: maximum number of events reached.\n");
            break;
        }
        strcpy(events[numEvents].event, input);
        events[numEvents].timestamp = time(NULL);
        numEvents++;
    }

    fclose(logFile);

    logFile = fopen("event_log.txt", "a");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    for (int i = 0; i < numEvents; i++) {
        fprintf(logFile, "%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }

    fclose(logFile);
    return 0;
}