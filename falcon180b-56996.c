//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 512

typedef struct event {
    char type[64];
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

FILE* logFile;
int numEvents;

void initLogger() {
    logFile = fopen("event.log", "a");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
    numEvents = 0;
}

void logEvent(const char* eventType, const char* message) {
    if (numEvents >= MAX_EVENTS) {
        printf("Log is full.\n");
        return;
    }

    Event event;
    strcpy(event.type, eventType);
    strcpy(event.message, message);
    event.timestamp = time(NULL);

    fprintf(logFile, "%s - %s\n", ctime(&event.timestamp), event.message);
    fflush(logFile);

    numEvents++;
}

void closeLogger() {
    fclose(logFile);
}

int main() {
    initLogger();

    logEvent("INFO", "Program started.");

    for (int i = 0; i < 10; i++) {
        logEvent("DEBUG", "Debug message #" + i);
    }

    logEvent("WARNING", "Something might be wrong.");

    logEvent("ERROR", "An error occurred.");

    closeLogger();

    return 0;
}